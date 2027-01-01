/**
 * @file S3Signer.h
 * @brief AWS Signature V4 for the few S3 calls the blob store makes.
 */

#pragma once

#include <drogon/HttpRequest.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>

#include <cstdlib>
#include <ctime>
#include <string>
#include <string_view>

namespace repo::s3sign
{

inline std::string hex(const unsigned char* data, size_t len)
{
    static const char* digits = "0123456789abcdef";
    std::string out;
    out.reserve(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out += digits[data[i] >> 4];
        out += digits[data[i] & 0x0f];
    }
    return out;
}

inline std::string sha256Hex(std::string_view data)
{
    unsigned char md[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    EVP_Digest(data.data(), data.size(), md, &len, EVP_sha256(), nullptr);
    return hex(md, len);
}

inline std::string hmac(const std::string& key, const std::string& data)
{
    unsigned char md[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    HMAC(EVP_sha256(), key.data(), static_cast<int>(key.size()),
         reinterpret_cast<const unsigned char*>(data.data()), data.size(), md, &len);
    return std::string(reinterpret_cast<const char*>(md), len);
}

/// @brief Add the x-amz-* and Authorization headers to a request.
/// @param path Request path; must need no URI encoding (bucket and hex keys).
/// The secret key comes from S3_SECRET_KEY.
inline void sign(const drogon::HttpRequestPtr& req, const std::string& method,
                 const std::string& endpoint, const std::string& path,
                 const std::string& accessKey, std::string_view body = {})
{
    // host[:port], exactly as the HTTP client sends it in the Host header
    auto host = endpoint;
    if (const auto scheme = host.find("://"); scheme != std::string::npos)
        host.erase(0, scheme + 3);
    if (const auto slash = host.find('/'); slash != std::string::npos)
        host.erase(slash);

    const auto now = std::time(nullptr);
    std::tm utc{};
    gmtime_r(&now, &utc);
    char stamp[17];
    std::strftime(stamp, sizeof stamp, "%Y%m%dT%H%M%SZ", &utc);
    const std::string amzDate = stamp;
    const auto date = amzDate.substr(0, 8);

    const char* regionEnv = std::getenv("S3_REGION");
    const std::string region = regionEnv ? regionEnv : "us-east-1";
    const char* secretEnv = std::getenv("S3_SECRET_KEY");
    const std::string secret = secretEnv ? secretEnv : "";

    const auto payload = sha256Hex(body);
    const std::string signedHeaders = "host;x-amz-content-sha256;x-amz-date";
    const auto canonical = method + "\n" + path + "\n\n" +
                           "host:" + host + "\n" +
                           "x-amz-content-sha256:" + payload + "\n" +
                           "x-amz-date:" + amzDate + "\n\n" +
                           signedHeaders + "\n" + payload;
    const auto scope = date + "/" + region + "/s3/aws4_request";
    const auto toSign = "AWS4-HMAC-SHA256\n" + amzDate + "\n" + scope + "\n" +
                        sha256Hex(canonical);
    const auto key =
        hmac(hmac(hmac(hmac("AWS4" + secret, date), region), "s3"), "aws4_request");
    const auto mac = hmac(key, toSign);

    req->addHeader("x-amz-date", amzDate);
    req->addHeader("x-amz-content-sha256", payload);
    req->addHeader("Authorization",
                   "AWS4-HMAC-SHA256 Credential=" + accessKey + "/" + scope +
                       ", SignedHeaders=" + signedHeaders + ", Signature=" +
                       hex(reinterpret_cast<const unsigned char*>(mac.data()),
                           mac.size()));
}

} // namespace repo::s3sign
