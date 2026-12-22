FROM mcr.microsoft.com/devcontainers/cpp:ubuntu26.04
USER root

RUN apt-get update  \
    && apt-get install -y --no-install-recommends \
    meson \
    ninja-build \
    clangd \
    clang-format \
    just \
    && rm -rf /var/lib/apt/lists/*

USER vscode
