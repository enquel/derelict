# Build environment for Felucca-based FM-1 firmware (JieLi toolchain is Linux x86-64 only).
FROM --platform=linux/amd64 debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
      python3 python3-pil python3-fonttools python3-numpy curl xz-utils git ca-certificates \
      gcc g++ make libc6-dev nodejs \
 && rm -rf /var/lib/apt/lists/*
# JieLi Linux toolchain (clang 4.0.1 for pi32v2)
RUN mkdir -p /opt/jieli && curl -fL --retry 3 https://pkgman.jieliapp.com/s/linux-toolchain | tar -xJ -C /opt/jieli \
 && ln -sfn "$(ls -d /opt/jieli/jieli-linux-toolchains-* | sort | tail -1)" /opt/jieli/toolchain
# The three AC79 SDK files the package needs (sparse, blobless clone)
RUN git clone --depth 1 --filter=blob:none --sparse --branch AC79NN_SDK_V1.2.1_2023-12-13 \
      https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git /opt/ac79 \
 && cd /opt/ac79 && git sparse-checkout set --no-cone /cpu/wl82/tools/uboot.boot /cpu/wl82/tools/cfg_tool.bin /cpu/wl82/tools/cfg/eq_cfg_hw.bin \
 && ls -la cpu/wl82/tools cpu/wl82/tools/cfg
ENV JIELI_TOOLCHAIN=/opt/jieli/toolchain AC79_SDK=/opt/ac79 JIELI_DOCKER=0
WORKDIR /work
