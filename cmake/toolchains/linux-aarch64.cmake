# Cross-compilation toolchain for 64-bit Linux ARM (AArch64).
# Debian/Ubuntu packages:
#   gcc-aarch64-linux-gnu g++-aarch64-linux-gnu libasound2-dev:arm64
# Configure ALSA discovery with:
#   PKG_CONFIG_LIBDIR=/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)
