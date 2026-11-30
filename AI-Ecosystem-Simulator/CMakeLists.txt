cmake_minimum_required(VERSION 3.25)

project(AI_Ecosystem_Simulator
        VERSION 0.1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)

# Warning flags shared by all ecosim targets
add_library(ecosim_warnings INTERFACE)

if (MSVC)
    target_compile_options(ecosim_warnings INTERFACE
        /W4     # High level warning
        /WX     # treat warnings as errors
    )
else()
    target_compile_options(ecosim_warnings INTERFACE
        -Wall -Wextra -Wpedantic        # standard "real" warnings
        -Wshadow                        # a local variable shadows another local variable
        -Werror                         # treat warnings as errors
    )
endif()

add_subdirectory(src/core)
add_subdirectory(src/headless)
