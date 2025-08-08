\
#include "px/px.h"
#include <SDL.h>
#include <string.h>
#include <stdlib.h>

// Host simulates a 256x224 SNES-like screen scaled up.
#define SNES_W 256
#define SNES_H 224
#define SCALE 3

static SDL_Window*   g_win = NULL;
static SDL_Renderer* g_ren = NULL;
static SDL_Texture*  g_tex = NULL;

// Simple VRAM/Palette/Tilemap
#define MAX_CHR_BYTES (64*1024)
static unsigned char g_chr[MAX_CHR_BYTES];
static int g_chr_bytes = 0;

static uint16_t g_cgram[256]; // 15-bit BGR, little endian like SNES CGRAM
static uint16_t g_bg_map[32*32]; // tile indices (only BG1 for demo)
static int g_scroll_x = 0, g_scroll_y = 0;

static uint32_t g_ticks0 = 0;

static uint32_t framebuffer[SNES_H][SNES_W];

static inline uint32_t snes15_to_rgba(uint16_t c) {
    // SNES: 0bbbbbgg gggrrrrr (but commonly documented as BGR15). We'll interpret as: bits 0-4 R, 5-9 G, 10-14 B
    uint8_t r5 = (c & 0x1F);
    uint8_t g5 = (c >> 5) & 0x1F;
    uint8_t b5 = (c >> 10) & 0x1F;
    uint8_t r = (r5 << 3) | (r5 >> 2);
    uint8_t g = (g5 << 3) | (g5 >> 2);
    uint8_t b = (b5 << 3) | (b5 >> 2);
    return (0xFFu<<24) | (r<<16) | (g<<8) | b;
}

// Render one 8x8 4bpp tile from g_chr to framebuffer at (dstx,dsty) using palette base 0
static void draw_tile4(int tile_index, int dstx, int dsty) {
    const unsigned char* base = g_chr + tile_index * 32; // 32 bytes per 4bpp tile
    if (base + 32 > g_chr + g_chr_bytes) return;

    for (int y=0; y<8; ++y) {
        unsigned char p0 = base[y*2+0];
        unsigned char p1 = base[y*2+1];
        unsigned char p2 = base[16 + y*2 + 0];
        unsigned char p3 = base[16 + y*2 + 1];
        for (int x=0; x<8; ++x) {
            int bit = 7 - x;
            int idx = ((p0>>bit)&1) | (((p1>>bit)&1)<<1) | (((p2>>bit)&1)<<2) | (((p3>>bit)&1)<<3);
            uint16_t col = g_cgram[idx]; // palette 0 for demo
            int sx = dstx + x;
            int sy = dsty + y;
            if (sx>=0 && sx<SNES_W && sy>=0 && sy<SNES_H) {
                framebuffer[sy][sx] = snes15_to_rgba(col);
            }
        }
    }
}

static void render_bg1(void) {
    // Very simple 32x32 tilemap
    for (int ty=0; ty<32; ++ty) {
        for (int tx=0; tx<32; ++tx) {
            int map_index = ty*32 + tx;
            int tile = g_bg_map[map_index] & 0x03FF; // ignore attributes for now
            // apply scroll
            int px = (tx*8 - g_scroll_x) % (32*8);
            int py = (ty*8 - g_scroll_y) % (32*8);
            if (px < -8) px += 32*8;
            if (py < -8) py += 32*8;
            // wrap to screen
            for (int oy=0; oy<8; ++oy)
                for (int ox=0; ox<8; ++ox) {
                    // draw into tmp to avoid multiple calls? Simplicity: call draw_tile4 once
                }
            draw_tile4(tile, px, py);
        }
    }
}

int _host_init(const PxInit* cfg) {
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS|SDL_INIT_TIMER) != 0) return -1;
    g_win = SDL_CreateWindow("px host",
                             SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             SNES_W*SCALE, SNES_H*SCALE, 0);
    if (!g_win) return -2;
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) return -3;
    g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SNES_W, SNES_H);
    if (!g_tex) return -4;
    (void)cfg;
    memset(framebuffer, 0, sizeof(framebuffer));
    g_ticks0 = SDL_GetTicks();
    return 0;
}

void _host_shutdown(void) {
    if (g_tex) SDL_DestroyTexture(g_tex);
    if (g_ren) SDL_DestroyRenderer(g_ren);
    if (g_win) SDL_DestroyWindow(g_win);
    SDL_Quit();
}

void _host_frame_begin(void) {
    // clear
    memset(framebuffer, 0, sizeof(framebuffer));
}

void _host_frame_end(void) {
    // draw bg1
    render_bg1();
    SDL_UpdateTexture(g_tex, NULL, framebuffer, SNES_W*sizeof(uint32_t));
    SDL_RenderClear(g_ren);
    SDL_RenderCopy(g_ren, g_tex, NULL, NULL);
    SDL_RenderPresent(g_ren);
}

int _host_bg_load_chr(int bg_id, const void* chr, int bytes) {
    (void)bg_id;
    if (bytes > MAX_CHR_BYTES) return -1;
    memcpy(g_chr, chr, bytes);
    g_chr_bytes = bytes;
    return 0;
}

int _host_bg_load_map(int bg_id, const PxTilemap* map) {
    (void)bg_id;
    if (map->tile_size != 8) return -1;
    int w = map->w, h = map->h;
    if (w*h > 32*32) return -2;
    memcpy(g_bg_map, map->data, sizeof(uint16_t)*w*h);
    return 0;
}

int _host_bg_set_scroll(int bg_id, int x, int y) {
    (void)bg_id;
    g_scroll_x = x;
    g_scroll_y = y;
    return 0;
}

int _host_palette_upload(int palette_id, const void* cgram, int colors) {
    (void)palette_id;
    if (colors > 256) return -1;
    memcpy(g_cgram, cgram, colors*sizeof(uint16_t));
    return 0;
}

struct PxPad _host_read_pad(int idx) {
    (void)idx;
    struct PxPad pad = {0};
    const Uint8* ks = SDL_GetKeyboardState(NULL);
    // Map arrows to D-pad, Z/X to A/B
    if (ks[SDL_SCANCODE_LEFT])  pad.buttons |= 0x0001;
    if (ks[SDL_SCANCODE_RIGHT]) pad.buttons |= 0x0002;
    if (ks[SDL_SCANCODE_UP])    pad.buttons |= 0x0004;
    if (ks[SDL_SCANCODE_DOWN])  pad.buttons |= 0x0008;
    if (ks[SDL_SCANCODE_Z])     pad.buttons |= 0x0010; // A
    if (ks[SDL_SCANCODE_X])     pad.buttons |= 0x0020; // B
    SDL_PumpEvents();
    return pad;
}

uint32_t _host_ticks(void) {
    return SDL_GetTicks() - g_ticks0;
}
