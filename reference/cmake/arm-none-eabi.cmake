# Toolchain file for the Cortex-M0+ cross build (UV-K5 DP32G030, UV-K1 PY32F071).
# arm-none-eabi-gcc must be on PATH (mise provides it: `mise run ref:arm-check`).
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_AR arm-none-eabi-ar)
set(CMAKE_RANLIB arm-none-eabi-ranlib)

# No linking of executables during compiler checks.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(BK48XX_CPU_FLAGS -mcpu=cortex-m0plus -mthumb)
string(JOIN " " CMAKE_C_FLAGS_INIT ${BK48XX_CPU_FLAGS} -ffunction-sections -fdata-sections)
set(CMAKE_C_FLAGS_RELEASE_INIT "-Os")
set(CMAKE_C_FLAGS_MINSIZEREL_INIT "-Os")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
