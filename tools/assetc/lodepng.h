\
/*
LodePNG version 20230410 (stripped)
MIT license.
*/
#ifndef LODEPNG_H
#define LODEPNG_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
  unsigned char* data;
  unsigned width, height;
} LodePNGImage;

unsigned lodepng_decode32(unsigned char** out, unsigned* w, unsigned* h,
                          const unsigned char* in, size_t insize);

unsigned lodepng_decode32_file(unsigned char** out, unsigned* w, unsigned* h, const char* filename);

void lodepng_free(void* p);
#ifdef __cplusplus
}
#endif
#endif
