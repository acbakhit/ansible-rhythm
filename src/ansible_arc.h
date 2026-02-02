#pragma once

#include "main.h"

#define ARC_NUM_PRESETS 8

typedef struct {
	uint16_t pattern[4][16];
	uint8_t note[4][16];
	bool mode[4];
	bool all[4];
	uint8_t now;
	uint8_t start;
	int8_t len;
	uint8_t dir;
	uint8_t scale[4];
	uint8_t octave[4];
	uint16_t offset[4];
	uint16_t range[4];
	uint16_t slew[4];
} levels_data_t;

extern levels_data_t l;

typedef struct {
	// uint32_t clock_period;
	uint8_t preset;
	levels_data_t l[ARC_NUM_PRESETS];
} levels_state_t;

typedef struct {
	uint16_t pos[4];
	int16_t speed[4];
	int8_t mult[4];
	uint8_t range[4];
	uint8_t mode;
	uint8_t shape;
	uint8_t friction;
	uint16_t force;
	uint8_t div[4];
} cycles_data_t;

extern cycles_data_t c;

typedef struct {
	// uint32_t clock_period;
	uint8_t preset;
	cycles_data_t c[ARC_NUM_PRESETS];
} cycles_state_t;

void set_mode_arc(void);
void handler_ArcFrontShort(s32 data);
void handler_ArcFrontLong(s32 data);
void arc_keytimer(void);
void refresh_arc_preset(void);
void handler_ArcPresetEnc(s32 data);
void handler_ArcPresetKey(s32 data);
void ii_arc(uint8_t* data, uint8_t len);

void default_levels(void);
void init_levels(void);
void resume_levels(void);
void clock_levels(uint8_t phase);
void ii_levels(uint8_t *d, uint8_t l);
void refresh_levels(void);
void refresh_levels_change(void);
void refresh_levels_config(void);
void handler_LevelsEnc(s32 data);
void handler_LevelsRefresh(s32 data);
void handler_LevelsKey(s32 data);
void handler_LevelsTr(s32 data);
void handler_LevelsTrNormal(s32 data);

void default_cycles(void);
void init_cycles(void);
void resume_cycles(void);
void clock_cycles(uint8_t phase);
void ii_cycles(uint8_t *d, uint8_t l);
void refresh_cycles(void);
void refresh_cycles_config(void);
void refresh_cycles_config_range(void);
void refresh_cycles_config_div(void);
void handler_CyclesEnc(s32 data);
void handler_CyclesRefresh(s32 data);
void handler_CyclesKey(s32 data);
void handler_CyclesTr(s32 data);
void handler_CyclesTrNormal(s32 data);

// RHYTHM - Simplified Mode (external clock only, no persistence)
// Data structures are defined locally in ansible_arc.c

// Keep these structures for flash state compatibility (even if unused in simplified mode)
typedef struct {
	uint8_t fill;           // Number of hits (0-32)
	uint8_t division;       // Pattern length/steps (1-32)
	int8_t rotation;        // Pattern rotation (-32 to +32)
	uint8_t pitch;          // CV output pitch (0-127 semitones)
	uint8_t gate_length;    // Gate/trigger duration (1-255 ms)
	bool mute;              // Track mute state
	uint8_t scale;          // Musical scale (0-7, 0=chromatic)
	uint8_t octave;         // Octave offset (0-5)
} rhythm_track_t;

typedef struct {
	rhythm_track_t tracks[4];  // 4 independent tracks
	uint8_t tempo;             // Internal tempo (40-300 BPM)
	uint8_t clock_div;         // Clock division (1,2,4,8,16,32)
	bool sync_mode;            // false=free, true=synced across tracks
	uint32_t clock_period;     // Clock period in ms
} rhythm_pattern_t;

typedef struct {
	uint8_t preset;                        // Current preset (0-7)
	rhythm_pattern_t patterns[ARC_NUM_PRESETS];  // 8 storable patterns
} rhythm_state_t;

// Function declarations
void default_rhythm(void);
void init_rhythm(void);
void resume_rhythm(void);
void clock_rhythm(uint8_t phase);
void ii_rhythm(uint8_t *d, uint8_t l);
void refresh_rhythm(void);
void handler_RhythmEnc(s32 data);
void handler_RhythmRefresh(s32 data);
void handler_RhythmKey(s32 data);
void handler_RhythmTr(s32 data);
void handler_RhythmTrNormal(s32 data);
