# NOTE didn't set CONFIGURE_DEPENDS since that makes MSBuild regenerate every cycle
# call cmake to reconfigure every add/removal of def file
file(GLOB_RECURSE DEF_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.def")

add_custom_target(def)

function(make_lib NAME LIB)
    # here we create the Sensus:: library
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
endfunction()


if (FALSE)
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

    make_lib("${NAME}" "${LIB}")
endforeach()
endif()

# now that that's done, we also have to add one other thing
# we source coredll from the Toradex SDK, and it's good enough to work here.
# TODO this is not Linux ready
set(COREDLL "${CE_SDK}/public/common/exp/lib/ARMV7/retail/coredll.lib")
make_lib("coredll" "${COREDLL}")


