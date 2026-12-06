add_library(runtime OBJECT)

target_sources(runtime
    PRIVATE
    syscalls.c
    sysmem.c
)

target_link_libraries(runtime
    PRIVATE
    barezynq_platform
)
