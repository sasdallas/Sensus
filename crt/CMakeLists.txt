add_library(minicrt STATIC 
    startup.c
    memcpy.c
)

link_libraries(minicrt)
