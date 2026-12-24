file(GLOB_RECURSE DEF_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.def")

add_custom_target(def)

foreach(FILENAME ${DEF_FILES})
    get_filename_component(DEF "${FILENAME}" ABSOLUTE)
    get_filename_component(NAME "${FILENAME}" NAME_WE)
    set(LIB "${CMAKE_CURRENT_BINARY_DIR}/${NAME}.lib")
    add_custom_command(
        OUTPUT "${LIB}"
        COMMAND "${CMAKE_AR}" /NOLOGO /MACHINE:ARM "/DEF:${DEF}" "/OUT:${LIB}"
        DEPENDS "${DEF}"
        VERBATIM
    )

    add_custom_target(generate_${NAME} ALL DEPENDS "${LIB}")
    add_library(Sensus::${NAME} SHARED IMPORTED GLOBAL)

    # now we can make this new fancy def target be a library that other
    # applications can link to
    set_target_properties(Sensus::${NAME} PROPERTIES
        IMPORTED_IMPLIB "${LIB}"
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/include/"
    )

    add_dependencies(Sensus::${NAME} generate_${NAME})

    # we should install within the SDK's arm folder
    install(FILES "${LIB}" DESTINATION Lib/arm)
    set_property(GLOBAL APPEND PROPERTY SDK_LIBRARIES "${NAME}")
endforeach()


