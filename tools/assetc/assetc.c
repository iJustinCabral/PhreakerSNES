\
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "lodepng.h"

typedef struct { unsigned w,h; uint8_t* rgba; } Image;

static int load_png(const char* path, Image* out) {
    unsigned char* img = NULL;
    unsigned w=0,h=0;
    unsigned err = lodepng_decode32_file(&img, &w, &h, path);
    if (err) {
        fprintf(stderr, "PNG decode not implemented in this scaffold. Replace lodepng.c with full decoder or link stb_image.\\n");
        return -1;
    }
    out->w = w; out->h = h; out->rgba = img;
    return 0;
}

static void free_image(Image* im) {
    if (im->rgba) lodepng_free(im->rgba);
    im->rgba = NULL;
}

static uint16_t rgb_to_snes(uint8_t r, uint8_t g, uint8_t b) {
    uint16_t r5 = r >> 3;
    uint16_t g5 = g >> 3;
    uint16_t b5 = b >> 3;
    return (r5) | (g5<<5) | (b5<<10);
}

// naive palette builder: first-come-first-serve up to 16 colors (ignores alpha==0 -> color 0)
static int build_palette(const Image* im, uint16_t* cgram, uint8_t* indices) {
    uint32_t palette_map[16]; // store RGB packed as 0xRRGGBB
    int pal_count = 0;
    for (unsigned i=0;i<im->w*im->h;i++) {
        uint8_t r = im->rgba[i*4+0];
        uint8_t g = im->rgba[i*4+1];
        uint8_t b = im->rgba[i*4+2];
        uint8_t a = im->rgba[i*4+3];
        if (a < 16) { indices[i] = 0; continue; } // transparent -> color 0
        uint32_t rgb = (r<<16)|(g<<8)|b;
        int found = -1;
        for (int p=0;p<pal_count;p++) if (palette_map[p]==rgb) { found=p; break; }
        if (found<0) {
            if (pal_count>=16) {
                fprintf(stderr, "Too many colors (>16). Quantization not implemented.\\n");
                return -1;
            }
            palette_map[pal_count] = rgb;
            cgram[pal_count] = rgb_to_snes(r,g,b);
            found = pal_count;
            pal_count++;
        }
        indices[i] = (uint8_t)found;
    }
    // ensure palette 0 is black/transparent
    if (pal_count==0) { cgram[0] = rgb_to_snes(0,0,0); pal_count=1; }
    return pal_count;
}

// pack 8x8 tile from indices into SNES 4bpp planar format
static void pack_tile4(const uint8_t* src, int stride, uint8_t* out32) {
    for (int y=0;y<8;y++) {
        uint8_t p0=0,p1=0,p2=0,p3=0;
        for (int x=0;x<8;x++) {
            uint8_t idx = src[y*stride + x] & 0x0F;
            int s = 7-x;
            p0 |= ((idx>>0)&1) << s;
            p1 |= ((idx>>1)&1) << s;
            p2 |= ((idx>>2)&1) << s;
            p3 |= ((idx>>3)&1) << s;
        }
        out32[y*2+0]=p0; out32[y*2+1]=p1;
        out32[16+y*2+0]=p2; out32[16+y*2+1]=p3;
    }
}

int main(int argc, char** argv) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <in.png> <out.chr> <out.pal>\\n", argv[0]);
        return 1;
    }
    const char* inpng = argv[1];
    const char* outchr = argv[2];
    const char* outpal = argv[3];

    Image img={0};
    if (load_png(inpng, &img)!=0) {
        fprintf(stderr, "Failed to load PNG.\\n");
        return 2;
    }

    if (img.w%8 || img.h%8) {
        fprintf(stderr, "Image size must be multiple of 8.\\n");
        free_image(&img);
        return 3;
    }

    uint8_t* indices = (uint8_t*)malloc(img.w*img.h);
    uint16_t cgram[16] = {0};
    int pal_count = build_palette(&img, cgram, indices);
    if (pal_count<0) { free(indices); free_image(&img); return 4; }

    size_t tiles_x = img.w/8, tiles_y = img.h/8;
    size_t num_tiles = tiles_x*tiles_y;
    size_t chr_size = num_tiles * 32;
    uint8_t* chr = (uint8_t*)malloc(chr_size);

    size_t t=0;
    for (size_t ty=0; ty<tiles_y; ++ty) {
        for (size_t tx=0; tx<tiles_x; ++tx) {
            const uint8_t* tile = indices + (ty*8)*img.w + tx*8;
            pack_tile4(tile, img.w, chr + t*32);
            t++;
        }
    }

    FILE* f = fopen(outchr, "wb");
    fwrite(chr, 1, chr_size, f);
    fclose(f);

    FILE* p = fopen(outpal, "wb");
    fwrite(cgram, sizeof(uint16_t), 16, p);
    fclose(p);

    free(chr);
    free(indices);
    free_image(&img);
    printf("Wrote %zu tiles (%zu bytes) and 16-color CGRAM to %s and %s\\n", num_tiles, chr_size, outchr, outpal);
    return 0;
}
