# Cross-compilation toolchain for 32-bit Linux ARM (ARMv7 hard-float / armhf).
# Debian/Ubuntu packages:
#   gcc-arm-linux-gnueabihf g++-arm-linux-gnueabihf libasound2-dev:armhf
# Configure ALSA discovery with:
#   PKG_CONFIG_LIBDIR=/usr/lib/arm-linux-gnueabihf/pkgconfig:/usr/share/pkgconfig

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR armv7l)
set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)
