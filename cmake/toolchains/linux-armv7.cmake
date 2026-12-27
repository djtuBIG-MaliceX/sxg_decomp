# Cross-compilation toolchain for 32-bit Linux ARM (ARMv7 hard-float / armhf).
# Debian/Ubuntu packages:
#   gcc-arm-linux-gnueabihf g++-arm-linux-gnueabihf libasound2-dev:armhf
# Configure ALSA discovery with:
#   PKG_CONFIG_LIBDIR=/usr/lib/arm-linux-gnueabihf/pkgconfig:/usr/share/pkgconfig

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR armv7l)
set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)

if(NOT DEFINED CMAKE_CROSSCOMPILING_EMULATOR)
    find_program(SXG_QEMU_ARMV7 NAMES qemu-arm-static qemu-arm)
    if(SXG_QEMU_ARMV7)
        set(CMAKE_CROSSCOMPILING_EMULATOR
            "${SXG_QEMU_ARMV7};-L;/usr/arm-linux-gnueabihf"
            CACHE STRING "Emulator for cross-compiled ARMv7 tests")
    endif()
endif()
