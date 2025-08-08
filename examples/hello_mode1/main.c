\
#include "px/px.h"
#include <stdio.h>
#include <string.h>

// Simple 4bpp tile (checkerboard) — 32 bytes, 8x8
static const unsigned char TILE0[32] = {
  // bitplanes 0 & 1 for 8 rows
  0xAA,0x00, 0x55,0x00, 0xAA,0x00, 0x55,0x00,
  0xAA,0x00, 0x55,0x00, 0xAA,0x00, 0x55,0x00,
  // bitplanes 2 & 3 for 8 rows (all zero -> use low colors)
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

// Build a 32x32 tilemap of TILE0
static uint16_t MAP[32*32];

// Simple 16-color palette in SNES BGR15 (little endian)
static uint16_t CGRAM[16];

static uint16_t snes_color(uint8_t r, uint8_t g, uint8_t b) {
    // convert 8-bit RGB to SNES BGR15: r5|g5<<5|b5<<10
    uint16_t r5 = r >> 3;
    uint16_t g5 = g >> 3;
    uint16_t b5 = b >> 3;
    return (r5) | (g5<<5) | (b5<<10);
}

int main(void) {
    PxInit init = { .target_fps = 60, .video_mode = 1 };
    if (px_init(&init) != 0) {
        fprintf(stderr, "px_init failed\\n");
        return 1;
    }

    // Create a gradient palette
    CGRAM[0] = snes_color(0,0,0);
    CGRAM[1] = snes_color(255,255,255);
    CGRAM[2] = snes_color(180,180,180);
    CGRAM[3] = snes_color(80,80,80);

    px_palette_upload(0, CGRAM, 16);
    // Upload CHR: duplicate TILE0 a few times
    unsigned char chr[32*16];
    for (int i=0;i<16;i++) memcpy(chr + i*32, TILE0, 32);
    px_bg_load_chr(0, chr, sizeof(chr));

    // Build tilemap
    for (int y=0; y<32; ++y) {
        for (int x=0; x<32; ++x) {
            MAP[y*32+x] = 0; // tile index 0, palette 0
        }
    }
    PxTilemap tm = { .data = MAP, .w = 32, .h = 32, .tile_size = 8 };
    px_bg_load_map(0, &tm);

    int scroll = 0;
    while (1) {
        px_frame_begin();
        PxPad p = px_read_pad(0);
        if (p.buttons & 0x0001) scroll -= 2;
        if (p.buttons & 0x0002) scroll += 2;
        px_bg_set_scroll(0, scroll, scroll/2);
        px_frame_end();
    }

    px_shutdown();
    return 0;
}
