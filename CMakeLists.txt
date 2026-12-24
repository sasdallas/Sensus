cmake_minimum_required(VERSION 3.22)
project(vSDK VERSION 1.0 LANGUAGES C)

if (NOT ${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    message(FATAL_ERROR "Only building on Windows is supported now, sorry!")
endif()

include(cmake/windows.cmake)

add_subdirectory("def")


# our end goal is to generate a full CMake package
include(CMakePackageConfigHelpers)
get_property(SDK_LIBRARIES GLOBAL PROPERTY SDK_LIBRARIES)
configure_package_config_file(
    cmake/SensusConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/SensusConfig.cmake"
    INSTALL_DESTINATION Lib/cmake/Sensus
)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/SensusConfig.cmake" DESTINATION Lib/cmake/Sensus)
install(DIRECTORY include/ DESTINATION Include)
