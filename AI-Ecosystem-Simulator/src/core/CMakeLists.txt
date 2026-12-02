add_library(ecosim_core STATIC
    version.cpp
    rng.cpp
    simulation.cpp
)

target_include_directories(ecosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ecosim_core PRIVATE ecosim_warnings)

target_compile_features(ecosim_core PUBLIC cxx_std_20)
