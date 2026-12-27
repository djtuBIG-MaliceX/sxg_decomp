# Cross-compilation toolchain for 64-bit Linux ARM (AArch64).
# Debian/Ubuntu packages:
#   gcc-aarch64-linux-gnu g++-aarch64-linux-gnu libasound2-dev:arm64
# Configure ALSA discovery with:
#   PKG_CONFIG_LIBDIR=/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

if(NOT DEFINED CMAKE_CROSSCOMPILING_EMULATOR)
    find_program(SXG_QEMU_AARCH64 NAMES qemu-aarch64-static qemu-aarch64)
    if(SXG_QEMU_AARCH64)
        set(CMAKE_CROSSCOMPILING_EMULATOR
            "${SXG_QEMU_AARCH64};-L;/usr/aarch64-linux-gnu"
            CACHE STRING "Emulator for cross-compiled AArch64 tests")
    endif()
endif()
