add_library(minicrt STATIC 
    startup.c
)


target_link_libraries(minicrt PUBLIC Sensus::runtime)
link_libraries(minicrt)
