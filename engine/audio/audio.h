/**
 * @file audio.h
 * @brief DECKFLOW2D Audio Engine
 * 
 * Audio system for sound effects and music.
 */

#ifndef DECKFLOW2D_AUDIO_H
#define DECKFLOW2D_AUDIO_H

#include "../core/types.h"
#include "../core/defs.h"

// ============================================
// AUDIO BUSES
// ============================================
#define AUDIO_MAX_BUSES 8
#define AUDIO_MAX_EFFECTS 16

typedef enum {
    EFFECT_NONE,
    EFFECT_REVERB,
    EFFECT_DELAY,
    EFFECT_CHORUS,
    EFFECT_DISTORTION,
    EFFECT_EQ,
} AudioEffectType;

// ============================================
// AUDIO STREAM
// ============================================
typedef enum {
    STREAM_TYPE_SAMPLE,    // WAV, OGG loaded in memory
    STREAM_TYPE_STREAMING,  // MP3, OGG streamed from disk
} AudioStreamType;

typedef struct DFAudioStream {
    AudioStreamType type;
    int sample_rate;
    int channels;
    int64_t length_samples;
    void* data;
    
    // For streaming
    FILE* file;
    bool loop;
    
} DFAudioStream;

DFAudioStream* audio_stream_load(const char* path);
void audio_stream_free(DFAudioStream* stream);

// ============================================
// AUDIO PLAYER (Music)
// ============================================
typedef struct DFAudioPlayer {
    DFAudioStream* stream;
    bool playing;
    bool loop;
    float volume;
    float pitch;
    float panning;
    float position;  // In seconds
} DFAudioPlayer;

DFAudioPlayer* audio_player_create(void);
void audio_player_free(DFAudioPlayer* player);

void audio_player_play(DFAudioPlayer* player);
void audio_player_stop(DFAudioPlayer* player);
void audio_player_pause(DFAudioPlayer* player);
void audio_player_set_stream(DFAudioPlayer* player, DFAudioStream* stream);
void audio_player_set_volume(DFAudioPlayer* player, float vol);  // 0.0 - 1.0
void audio_player_set_pitch(DFAudioPlayer* player, float pitch);  // 0.5 - 2.0
void audio_player_set_panning(DFAudioPlayer* player, float pan);  // -1.0 to 1.0
void audio_player_set_pos(DFAudioPlayer* player, float pos);
void audio_player_set_loop(DFAudioPlayer* player, bool loop);

float audio_player_get_pos(DFAudioPlayer* player);
bool audio_player_is_playing(DFAudioPlayer* player);

// ============================================
// AUDIO STREAM PLAYER (SFX)
// ============================================
typedef struct DFAudioStreamPlayer {
    DFAudioStream* stream;
    int active_instances;
    int polyphony;
    float volume;
    float pitch_scale;
    float default_volume;
    float default_pitch;
    bool mix_with_same;
} DFAudioStreamPlayer;

DFAudioStreamPlayer* stream_player_create(void);
void stream_player_free(DFAudioStreamPlayer* player);

void stream_player_play(DFAudioStreamPlayer* player, int from_pos);
void stream_player_stop(DFAudioStreamPlayer* player);
void stream_player_set_stream(DFAudioStreamPlayer* player, DFAudioStream* stream);
void stream_player_set_volume_db(DFAudioStreamPlayer* player, float db);  // In decibels
void stream_player_set_pitch_scale(DFAudioStreamPlayer* player, float scale);

// ============================================
// SOUND EFFECTS
// ============================================
typedef struct DFSoundEffect {
    DFAudioStream* stream;
} DFSoundEffect;

DFSoundEffect* sfx_load(const char* path);
void sfx_free(DFSoundEffect* sfx);
void sfx_play(DFSoundEffect* sfx, float volume, float pitch);

// ============================================
// MIDI (Optional)
// ============================================
#ifdef DF_FEATURE_MIDI
typedef struct DFMidiPlayer {
    void* midi_handle;
    int current_track;
    int polyphony;
} DFMidiPlayer;

DFMidiPlayer* midi_load(const char* path);
void midi_free(DFMidiPlayer* midi);
void midi_play(DFMidiPlayer* midi);
void midi_stop(DFMidiPlayer* midi);
void midi_setinstrument(DFMidiPlayer* midi, int channel, int instrument);
#endif

// ============================================
// AUDIO SERVER
// ============================================
typedef struct DFAudioServer {
    float master_volume;
    float bus_volumes[AUDIO_MAX_BUSES];
    float bus_panning[AUDIO_MAX_BUSES];
    bool bus_muted[AUDIO_MAX_BUSES];
    
    // Output
    int sample_rate;
    int mix_rate;
    int buffer_size;
    
    // Players
    DFAudioPlayer* music_player;
    DFAudioStreamPlayer* sfx_player;
    
} DFAudioServer;

DFAudioServer* audio_server_create(void);
void audio_server_free(DFAudioServer* server);

void audio_server_init(int sample_rate, int mix_rate);
void audio_server_finish(void);

void audio_server_update(DFAudioServer* server, float delta);

void audio_server_set_master_volume(DFAudioServer* server, float vol);
float audio_server_get_master_volume(DFAudioServer* server);

void audio_server_set_bus_volume(DFAudioServer* server, int bus, float vol);
void audio_server_set_bus_pan(DFAudioServer* server, int bus, float pan);
void audio_server_mute_bus(DFAudioServer* server, int bus, bool mute);

// Music controls
void audio_server_play_music(DFAudioServer* server, const char* path, float vol, bool loop);
void audio_server_stop_music(DFAudioServer* server);
void audio_server_pause_music(DFAudioServer* server);
void audio_server_resume_music(DFAudioServer* server);

// SFX
void audio_server_play_sfx(DFAudioServer* server, const char* path, float vol);

#endif // DECKFLOW2D_AUDIO_H
