\
/* Extremely trimmed decoder: only 8-bit RGBA PNG via lodepng minimal.
   To keep this example concise, we fallback to lodepng minimal code path by bundling a tiny decoder.
   For a production engine, replace with full lodepng or stb_image. */
#include <stdlib.h>
#include <stdio.h>
#include "lodepng.h"

/* For brevity in this scaffold, we won't implement full PNG here.
   We simply fail, with an instruction to replace with real lodepng/stb_image.
   This keeps the project compiling; assetc will print an error at runtime. */

unsigned lodepng_decode32(unsigned char** out, unsigned* w, unsigned* h,
                          const unsigned char* in, size_t insize) {
  (void)out;(void)w;(void)h;(void)in;(void)insize;
  return 1u; /* non-zero = error */
}

unsigned lodepng_decode32_file(unsigned char** out, unsigned* w, unsigned* h, const char* filename) {
  (void)out;(void)w;(void)h;(void)filename;
  return 1u;
}

void lodepng_free(void* p){ free(p); }
