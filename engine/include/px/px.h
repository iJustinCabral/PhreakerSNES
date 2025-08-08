\
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct PxInit { int target_fps; int video_mode; } PxInit;
typedef struct PxTilemap { const void* data; int w,h; int tile_size; } PxTilemap;
typedef struct PxPad { uint16_t buttons; } PxPad;

// Lifecycle
int  px_init(const PxInit* cfg);
void px_shutdown(void);
void px_frame_begin(void);
void px_frame_end(void);

// Video
int  px_bg_load_chr(int bg_id, const void* chr, int bytes);
int  px_bg_load_map(int bg_id, const PxTilemap* map);
int  px_bg_set_scroll(int bg_id, int x, int y);
int  px_palette_upload(int palette_id, const void* cgram, int colors);

// Sprites (stubbed for demo)
int  px_obj_upload(const void* oam, int count);

// Audio (stub for now)
int  px_sfx_play(int sfx_id, int vol, int pan);
int  px_bgm_start(int track_id);
void px_audio_tick(void);

// Input
PxPad px_read_pad(int idx);

// Timing
uint32_t px_ticks(void);

#ifdef __cplusplus
}
#endif
