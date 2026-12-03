add_executable(ecosim_tests
    version_tests.cpp
    rng_tests.cpp
    simulation_tests.cpp
    cli_tests.cpp
)

target_link_libraries(ecosim_tests PRIVATE
    ecosim_cli
    ecosim_core
    ecosim_warnings
    Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(ecosim_tests)
