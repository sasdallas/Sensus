set(CE_SDK "C:/WINCE700" CACHE STRING "Windows CE SDK path")

if (NOT IS_DIRECTORY "${CE_SDK}")
    message(FATAL_ERROR "Windows CE SDK does not exist! You can install it from Microsoft's website. ARMv7 compilers!")
endif()


# TODO This can be done better
set(CE_TOOLCHAIN_ROOT "${CE_SDK}/sdk/bin/i386/")
set(CE_TOOLCHAIN_ARM_ROOT "${CE_TOOLCHAIN_ROOT}/arm")

set(CMAKE_C_COMPILER "${CE_TOOLCHAIN_ARM_ROOT}/cl.exe")
set(CMAKE_CXX_COMPILER "${CE_TOOLCHAIN_ARM_ROOT}/cl.exe")
set(CMAKE_LINKER "${CE_TOOLCHAIN_ARM_ROOT}/link.exe")
set(CMAKE_AR "${CE_TOOLCHAIN_ROOT}/lib.exe")
set(CMAKE_RC_COMPILER "${CE_TOOLCHAIN_ROOT}/rc.exe")

set(CMAKE_FIND_ROOT_PATH "${CE_SDK}/public/common/sdk")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

add_compile_definitions(_WIN32_WCE=0x700 UNDER_CE WINCE)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /subsystem:windowsce,7.00")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /subsystem:windowsce,7.00")
