# Build from the repository root, after scripts/fetch-libraries.sh has checked
# out the shared libraries. The root package.json makes them npm workspaces.

ARG NODE_IMAGE=node:22-slim

FROM ${NODE_IMAGE} AS deps
ARG NPM_REGISTRY=https://registry.npmjs.org
ENV NPM_CONFIG_REGISTRY=$NPM_REGISTRY
WORKDIR /build
COPY package.json package-lock.json ./
COPY libraries/ libraries/
COPY frontend/package.json frontend/
RUN npm ci

FROM deps AS build
ARG NEXT_BASE_PATH=""
ARG BACKEND_URL=http://backend:5000
ENV NEXT_TELEMETRY_DISABLED=1
ENV NEXT_BASE_PATH=${NEXT_BASE_PATH}
ENV NEXT_PUBLIC_BASE_PATH=${NEXT_BASE_PATH}
ENV BACKEND_URL=${BACKEND_URL}
COPY frontend/ frontend/
RUN npm run build --workspace frontend

# Standalone output mirrors the workspace root, so server.js is in frontend/
FROM ${NODE_IMAGE} AS runner
WORKDIR /app
ENV NODE_ENV=production
ENV NEXT_TELEMETRY_DISABLED=1
ENV PORT=3000
ENV HOSTNAME=0.0.0.0
COPY --from=build --chown=node:node /build/frontend/.next/standalone/ ./
COPY --from=build --chown=node:node /build/frontend/.next/static ./frontend/.next/static
COPY --from=build --chown=node:node /build/frontend/public ./frontend/public
USER node
EXPOSE 3000
CMD ["node", "frontend/server.js"]
