# Stage 1: Hermetic Bazel 9 build & verification environment
FROM ubuntu:24.04 AS builder
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    curl \
    g++ \
    git \
    python3 \
    unzip \
    zip \
    && rm -rf /var/lib/apt/lists/*

# Install Bazelisk as /usr/local/bin/bazel (reads .bazelversion)
ARG BAZELISK_VERSION=v1.25.0
RUN curl -fsSL "https://github.com/bazelbuild/bazelisk/releases/download/${BAZELISK_VERSION}/bazelisk-linux-amd64" \
    -o /usr/local/bin/bazel && chmod +x /usr/local/bin/bazel

WORKDIR /workspace
COPY . .

# Run ASan + UBSan gate first, then build clean production binary & run standard tests last
RUN bazel test --config=ci --config=asan //... && \
    bazel test --config=ci //... && \
    bazel build --config=ci -c opt //src/app:telemetry_app

# Stage 2: Minimal runtime image containing only the stripped production binary
FROM ubuntu:24.04 AS runtime
WORKDIR /app
COPY --from=builder /workspace/bazel-bin/src/app/telemetry_app /app/telemetry_app
ENTRYPOINT ["/app/telemetry_app"]
