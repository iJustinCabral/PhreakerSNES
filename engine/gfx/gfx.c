#include "px/px.h"
#include <stddef.h>

// The platform layer provides the concrete implementations. These symbols are
// defined in platform/host/host.c for now.

int  _host_init(const PxInit*);
void _host_shutdown(void);
void _host_frame_begin(void);
void _host_frame_end(void);
int  _host_bg_load_chr(int, const void*, int);
int  _host_bg_load_map(int, const PxTilemap*);
int  _host_bg_set_scroll(int, int, int);
int  _host_palette_upload(int, const void*, int);
struct PxPad _host_read_pad(int);
uint32_t _host_ticks(void);

int  px_init(const PxInit* cfg) { return _host_init(cfg); }
void px_shutdown(void) { _host_shutdown(); }
void px_frame_begin(void){ _host_frame_begin(); }
void px_frame_end(void){ _host_frame_end(); }
int  px_bg_load_chr(int id, const void* chr, int bytes){ return _host_bg_load_chr(id, chr, bytes); }
int  px_bg_load_map(int id, const PxTilemap* map){ return _host_bg_load_map(id, map); }
int  px_bg_set_scroll(int id, int x, int y){ return _host_bg_set_scroll(id, x, y); }
int  px_palette_upload(int id, const void* c, int n){ return _host_palette_upload(id, c, n); }
struct PxPad px_read_pad(int idx){ return _host_read_pad(idx); }
uint32_t px_ticks(void){ return _host_ticks(); }
