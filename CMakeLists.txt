cmake_minimum_required(VERSION 3.20.0)

if(CONFIG_ZMK_SOFLE_RGB)
    zephyr_library()
    zephyr_library_sources(src/layer_rgb.c)
    zephyr_library_include_directories(src)
    zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
endif()
