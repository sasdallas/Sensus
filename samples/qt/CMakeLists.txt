project(SampleQt VERSION 1.0 LANGUAGES CXX)

add_executable(
    SampleQt
    Sample.cpp
)

string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

target_compile_options(SampleQt PRIVATE /GR-)
target_compile_definitions(SampleQt PRIVATE QT_NO_EXCEPTIONS)

target_link_libraries(SampleQt
    minicrt
    Sensus::QtHeaders
    Sensus::Qt5Core
    Sensus::Qt5Gui
    Sensus::QtVictoriaIF
    Sensus::GLES
)
