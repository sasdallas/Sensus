project(SampleDebugString VERSION 1.0 LANGUAGES C)

add_executable(
    SampleDebugString
    Sample.c
)

target_link_libraries(SampleDebugString minicrt)
