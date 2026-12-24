cmake_minimum_required(VERSION 3.22)
project(SensusSDK VERSION 1.0 LANGUAGES C)

if (NOT ${CMAKE_SYSTEM_NAME} STREQUAL "Sensus")
    message(FATAL_ERROR "You should cross compile! Use -DCMAKE_TOOLCHAIN_FILE=\"cmake\\windows.cmake\"")
endif()

# include(cmake/windows.cmake)
message(STATUS "System:       ${CMAKE_SYSTEM_NAME}")
message(STATUS "Version:      ${CMAKE_SYSTEM_VERSION}")
message(STATUS "Processor:    ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "C compiler:   ${CMAKE_C_COMPILER}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Linker:       ${CMAKE_LINKER}")
message(STATUS "Archiver:     ${CMAKE_AR}")
message(STATUS "Cross:        ${CMAKE_CROSSCOMPILING}")
message(STATUS "Generator:    ${CMAKE_GENERATOR}")
message(STATUS "Platform:     ${CMAKE_GENERATOR_PLATFORM}")
message(STATUS "Toolset:      ${CMAKE_GENERATOR_TOOLSET}")
message(STATUS "SDK:          ${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")

include_directories("include")

include(cmake/qt.cmake)

# now the actual things
add_subdirectory("def")
add_subdirectory("crt")
add_subdirectory("samples")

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
