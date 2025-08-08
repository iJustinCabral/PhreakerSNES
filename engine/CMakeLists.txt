file(GLOB ENGINE_HEADERS include/px/*.h)
add_library(px STATIC
  core/core.c
  gfx/gfx.c
  platform/host/host.c
)

target_include_directories(px PUBLIC include)
# SDL2 for host runtime
find_package(SDL2 REQUIRED)
target_include_directories(px PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(px PRIVATE ${SDL2_LIBRARIES})
