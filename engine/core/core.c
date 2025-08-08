#include "px/px.h"

int px_sfx_play(int sfx_id, int vol, int pan) { (void)sfx_id;(void)vol;(void)pan; return 0; }
int px_bgm_start(int track_id) { (void)track_id; return 0; }
void px_audio_tick(void) {}
int  px_obj_upload(const void* oam, int count) { (void)oam; (void)count; return 0; }
