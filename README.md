# SNES-Compatible 2D Engine Scaffold

## Build (host runtime + example)
Requirements:
- CMake >= 3.16
- SDL2 development libraries

```bash
mkdir build && cd build
cmake .. -DBUILD_EXAMPLES=ON
cmake --build .
./examples/hello_mode1/hello_mode1
```

## Tools
`assetc` converts a PNG tilesheet (multiples of 8x8) into SNES 4bpp CHR and a 16-color CGRAM palette.

> NOTE: The bundled `lodepng.c` is a **stub** in this scaffold to keep the sample short. Replace it with the real lodepng sources (or link `stb_image`) to enable PNG decoding.

Usage:
```bash
./tools/assetc/assetc input.png out.chr out.pal
```

## Layout
See `snes_engine_design.md` for the planned architecture and milestones.
