add_library(ecosim_cli STATIC cli.cpp)
target_include_directories(ecosim_cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ecosim_cli PRIVATE ecosim_warnings)
target_compile_features(ecosim_cli PUBLIC cxx_std_20)

add_executable(ecosim_headless main.cpp)
target_link_libraries(ecosim_headless PRIVATE ecosim_cli ecosim_core ecosim_warnings)
