add_executable(hello_mode1 main.c)
target_link_libraries(hello_mode1 PRIVATE px)
target_include_directories(hello_mode1 PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
