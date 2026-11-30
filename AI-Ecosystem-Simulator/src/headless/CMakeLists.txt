add_executable(ecosim_headless
    main.cpp
)

target_link_libraries(ecosim_headless PRIVATE ecosim_core ecosim_warnings)
