#pragma once

#include <drogon/HttpController.h>

namespace repo
{
class RegistryV2Ctrl : public drogon::HttpController<RegistryV2Ctrl>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(RegistryV2Ctrl::ping, "/v2", drogon::Get);
    ADD_METHOD_TO(RegistryV2Ctrl::ping, "/v2/", drogon::Get);
    ADD_METHOD_TO(RegistryV2Ctrl::ping, "/v2", drogon::Head);
    ADD_METHOD_TO(RegistryV2Ctrl::ping, "/v2/", drogon::Head);
    ADD_METHOD_TO(RegistryV2Ctrl::catalog, "/v2/_catalog", drogon::Get);
// Repository names may have any number of parts from two up, as in
// owner/project/image. The first part is ns, the rest is name.
#define REPO "/v2/([^/]+)/(.+)"
#define UPLOAD REPO "/blobs/uploads/([^/]+)"
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::tags, REPO "/tags/list", drogon::Get);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::startUpload,
                         REPO "/blobs/uploads/?", drogon::Post);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::uploadStatus, UPLOAD, drogon::Get,
                         drogon::Head);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::patchUpload, UPLOAD, drogon::Patch);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::completeUpload, UPLOAD, drogon::Put);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::cancelUpload, UPLOAD, drogon::Delete);
#define BLOB REPO "/blobs/(sha256:[a-f0-9]+)"
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::headBlob, BLOB, drogon::Head);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::getBlob, BLOB, drogon::Get);
#define MANIFEST REPO "/manifests/([^/]+)"
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::headManifest, MANIFEST, drogon::Head);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::getManifest, MANIFEST, drogon::Get);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::putManifest, MANIFEST, drogon::Put);
    ADD_METHOD_VIA_REGEX(RegistryV2Ctrl::deleteManifest, MANIFEST,
                         drogon::Delete);
#undef REPO
#undef UPLOAD
#undef BLOB
#undef MANIFEST
    METHOD_LIST_END

    void ping(const drogon::HttpRequestPtr&,
              std::function<void(const drogon::HttpResponsePtr&)>&&);
    void catalog(const drogon::HttpRequestPtr&,
                 std::function<void(const drogon::HttpResponsePtr&)>&&);
    void tags(const drogon::HttpRequestPtr&,
              std::function<void(const drogon::HttpResponsePtr&)>&&,
              const std::string&, const std::string&);
    void startUpload(const drogon::HttpRequestPtr&,
                     std::function<void(const drogon::HttpResponsePtr&)>&&,
                     const std::string&, const std::string&);
    void uploadStatus(const drogon::HttpRequestPtr&,
                      std::function<void(const drogon::HttpResponsePtr&)>&&,
                      const std::string&, const std::string&, const std::string&);
    void patchUpload(const drogon::HttpRequestPtr&,
                     std::function<void(const drogon::HttpResponsePtr&)>&&,
                     const std::string&, const std::string&, const std::string&);
    void completeUpload(const drogon::HttpRequestPtr&,
                        std::function<void(const drogon::HttpResponsePtr&)>&&,
                        const std::string&, const std::string&,
                        const std::string&);
    void cancelUpload(const drogon::HttpRequestPtr&,
                      std::function<void(const drogon::HttpResponsePtr&)>&&,
                      const std::string&, const std::string&,
                      const std::string&);
    void headBlob(const drogon::HttpRequestPtr&,
                  std::function<void(const drogon::HttpResponsePtr&)>&&,
                  const std::string&, const std::string&, const std::string&);
    void getBlob(const drogon::HttpRequestPtr&,
                 std::function<void(const drogon::HttpResponsePtr&)>&&,
                 const std::string&, const std::string&, const std::string&);
    void headManifest(const drogon::HttpRequestPtr&,
                      std::function<void(const drogon::HttpResponsePtr&)>&&,
                      const std::string&, const std::string&, const std::string&);
    void getManifest(const drogon::HttpRequestPtr&,
                     std::function<void(const drogon::HttpResponsePtr&)>&&,
                     const std::string&, const std::string&, const std::string&);
    void putManifest(const drogon::HttpRequestPtr&,
                     std::function<void(const drogon::HttpResponsePtr&)>&&,
                     const std::string&, const std::string&, const std::string&);
    void deleteManifest(const drogon::HttpRequestPtr&,
                        std::function<void(const drogon::HttpResponsePtr&)>&&,
                        const std::string&, const std::string&,
                        const std::string&);
};
} // namespace repo
