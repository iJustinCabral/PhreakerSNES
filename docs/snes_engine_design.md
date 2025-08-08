# SNES-Compatible 2D Game Engine — Design Document

## Vision
Create a modular, open-source C-based 2D game engine capable of running on Linux, macOS, and Windows, with the ability to compile for modern platforms **and** generate valid SNES-compatible ROM binaries.

The core system will expose a **stable C API** and hide platform-specific implementations behind modular backends. This ensures that internal changes never break user-facing APIs.

---

## Project Goals
- **Dual Target**: Modern runtime & SNES ROM output.
- **Black-box core** with stable public API.
- **Cross-platform support**: Linux, macOS, Windows.
- **SNES hardware compliance** based on official dev manual.
- **Open-source** and modular for future expansion.
- **Asset pipeline** for graphics, audio, and map data.

---

## Repository Structure
```
/engine
  /include/px     # Public C headers (stable API)
  /core           # Platform-agnostic core systems
  /gfx            # Renderer facade (BG/OBJ, palettes, Mode 7 helpers)
  /audio          # Audio API (SFX/music)
  /input          # Input reading
  /time           # Timing/VBlank API
  /vmem           # VRAM/WRAM abstractions, DMA queues
  /platform
    /host         # SDL2/minimal OS runtime + software PPU/APU
    /snes         # 65c816 glue, PPU/APU driver
  /tools
    assetc/       # Asset compiler (PNG→CHR, etc.)
    romlink/      # ROM linker/packer
  /examples
  /tests
/cmake
/docs
```

---

## Public API Sketch
```c
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PxInit { int target_fps; int video_mode; } PxInit;
typedef struct PxImage { const void* data; int w,h,bpp; } PxImage;
typedef struct PxTilemap { const void* data; int w,h; int tile_size; } PxTilemap;

// Lifecycle
int  px_init(const PxInit* cfg);
void px_shutdown(void);
void px_frame_begin(void);
void px_frame_end(void);

// Video
int  px_bg_load_chr(int bg_id, const void* chr, int bytes);
int  px_bg_load_map(int bg_id, const PxTilemap* map);
int  px_bg_set_scroll(int bg_id, int x, int y);
int  px_obj_upload(const void* oam, int count);
int  px_palette_upload(int palette_id, const void* cgram, int colors);

// Audio
int  px_sfx_play(int sfx_id, int vol, int pan);
int  px_bgm_start(int track_id);
void px_audio_tick(void);

// Input
typedef struct PxPad { uint16_t buttons; } PxPad;
PxPad px_read_pad(int idx);

// DMA
int  px_dma_enqueue(const void* src, uint16_t vram_addr, uint16_t bytes);

// Timing
uint32_t px_ticks(void);

#ifdef __cplusplus
}
#endif
```

---

## SNES-Specific Implementation Notes

### Memory Map
- Start with **LoROM (Mode 20)**; later add **HiROM (Mode 21)**.
- Populate cartridge header at `$FFB0–$FFDF` (title, map mode, ROM/RAM size, checksums).

### Video
- Wrap PPU registers ($2100–$213F) in BG/OBJ functions.
- Manage VRAM via $2116/$2117 (address) + $2118/$2119 (data).
- Upload palettes via $2121/$2122.
- Upload OAM data via $2102/$2103 (addr) + $2104 (data).

### Input
- Read controllers via $4218–$421F.
- Enable pad reading via $4200.

### Timing
- Use $4210 (NMI flag) & $4212 (VBlank) for sync.

### Audio
- Upload BRR samples to SPC700 via $2140–$2143.
- Control DSP registers for playback.

---

## Toolchain Components
1. **Asset Compiler (assetc)**
   - PNG → CHR (4bpp/8bpp)
   - Map → SC
   - Palette → CGRAM
   - WAV/AIFF → BRR

2. **ROM Linker (romlink)**
   - Organizes ROM banks for Mode 20/21
   - Writes SNES header
   - Computes checksum & complement

---

## Milestones Checklist
- [ ] **1. Scaffold + Headers**
- [ ] **2. Host Renderer + Input**
- [ ] **3. Asset Pipeline v1**
- [ ] **4. SNES Memory/DMA Glue**
- [ ] **5. ROM Packer + Header**
- [ ] **6. APU Upload + SFX**
- [ ] **7. First Playable Demo**
- [ ] **8. HiROM Target + Advanced Effects**

---

## Future Expansion
- SA-1, Super FX, DSP chip support
- Mode 7 helpers
- H-DMA special effects
- Advanced audio driver
