cmake_minimum_required(VERSION 3.20.0)

if(CONFIG_ZMK_SOFLE_RGB)
    target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/layer_rgb.c)
    target_include_directories(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)
endif()
