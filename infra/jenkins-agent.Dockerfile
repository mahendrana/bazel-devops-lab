FROM jenkins/ssh-agent:latest-jdk21

USER root

ENV DEBIAN_FRONTEND=noninteractive

# Install C++20 toolchain, CMake, Ninja, Python, and utilities
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    g++ \
    cmake \
    ninja-build \
    git \
    curl \
    ca-certificates \
    python3 \
    python3-pip \
    unzip \
    && rm -rf /var/lib/apt/lists/*

# Install Bazelisk as /usr/local/bin/bazel (resolves Bazel version from .bazelversion / MODULE.bazel)
RUN ARCH=$(dpkg --print-architecture) && \
    if [ "$ARCH" = "amd64" ]; then BAZELISK_ARCH="amd64"; else BAZELISK_ARCH="arm64"; fi && \
    curl -fsSL "https://github.com/bazelbuild/bazelisk/releases/latest/download/bazelisk-linux-${BAZELISK_ARCH}" \
      -o /usr/local/bin/bazel && \
    chmod +x /usr/local/bin/bazel

# Install JFrog CLI (jf) for Artifactory uploads and build-info publishing
RUN curl -fL https://install-cli.jfrog.io | sh

# Create persistent cache directories owned by the jenkins agent user
RUN mkdir -p /home/jenkins/.cache/bazel /home/jenkins/.jfrog && \
    chown -R jenkins:jenkins /home/jenkins/.cache /home/jenkins/.jfrog

USER jenkins