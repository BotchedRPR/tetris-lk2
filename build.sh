#!/bin/bash

set -e

# Parameters
if [ $# -eq 0 ]; then
echo "Usage: ARCH_arm64_TOOLCHAIN_PREFIX=aarch64-linux-gnu- ./build.sh <device codename>"
fi

# Default Toolchain
if [[ $ARCH_arm64_TOOLCHAIN_PREFIX -eq 0 ]] ; then
echo '$ARCH_arm64_TOOLCHAIN_PREFIX is not set, setting to aarch64-linux-gnu-' >&2
export ARCH_arm64_TOOLCHAIN_PREFIX=aarch64-linux-gnu-
fi

# LK build
make $1 LK_AS=BL2_EXT TEE=teei -j32
./mkimage  build-$1/lk.bin ./bl2_ext.cfg > build-$1/lk-bl2_ext.img
make $1 LK_AS=AEE -j32
./mkimage  build-$1/lk.bin ./aee.cfg > build-$1/lk-aee.img
make $1 -j32
./mkimage  build-$1/lk.bin ./lk.cfg > build-$1/lk-lk.img
cat build-$1/lk-aee.img build-$1/lk-bl2_ext.img build-$1/lk-lk.img main_dtb_header.bin > build-$1/lk.img
 
