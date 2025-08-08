add_executable(assetc assetc.c lodepng.c)
target_include_directories(assetc PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
