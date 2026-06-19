/**
 * @file main.h
 * @brief DECKFLOW2D Main Header
 * 
 * Include this file to use the engine.
 */

#ifndef DECKFLOW2D_MAIN_H
#define DECKFLOW2D_MAIN_H

#include "core/defs.h"
#include "core/types.h"
#include "scene/node.h"
#include "renderer/renderer.h"
#include "physics/physics.h"
#include "audio/audio.h"
#include "input/input.h"
#include "ui/ui.h"

// ============================================
// VERSION
// ============================================
#define DECKFLOW_VERSION \
    DECKFLOW_VERSION_MAJOR, DECKFLOW_VERSION_MINOR, DECKFLOW_VERSION_PATCH

// ============================================
// ENGINE
// ============================================
typedef struct DFEngine {
    void* platform_data;
    
    // Main loop
    bool running;
    bool paused;
    float time_scale;
    double elapsed;
    uint64_t frame;
    
    // Delta time
    float delta;
    float physics_delta;
    
    // Systems
    DFSceneTree* scene;
    DFRenderer* renderer;
    DFInputServer* input;
    DFAudioServer* audio;
    DFWorld* physics;
    
} DFEngine;

// Engine functions
DFEngine* engine_get_singleton(void);
void engine_init(void);
void engine_main_loop(void);
void engine_finish(void);
void engine_pause(void);
void engine_resume(void);
void engine_set_time_scale(float scale);
float engine_get_time_scale(void);

// ============================================
// MAIN ENTRY POINT
// ============================================

// Define DECKFLOW_MAIN in your main.c
#ifdef DECKFLOW_MAIN

int deckflow_main(int argc, char* argv[]);

#ifdef _WIN32
#include <windows.h>
int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int show) {
    (void)h; (void)p; (void)cmd; (void)show;
    return deckflow_main(__argc, __argv);
}
#else
int main(int argc, char* argv[]) {
    return deckflow_main(argc, argv);
}
#endif

#endif // DECKFLOW_MAIN

// ============================================
// SCENE TREE HELPERS
// ============================================

// Get current scene
static inline DFSceneTree* engine_get_scene(void) {
    return engine_get_singleton()->scene;
}

// Get root node
static inline DFNode* engine_get_root(void) {
    return engine_get_singleton()->scene->root;
}

// ============================================
// RESOURCE LOADING
// ============================================
typedef struct DFResourceLoader {
    void (*register_extensions)(void);
    DFAudioStream* (*load_audio)(const char* path);
    Texture2D* (*load_texture)(const char* path);
    DFFont* (*load_font)(const char* path);
} DFResourceLoader;

void resource_add_custom_loader(DFResourceLoader* loader);
Texture2D* resource_load_texture(const char* path);
DFAudioStream* resource_load_audio(const char* path);
DFFont* resource_load_font(const char* path, float size);

// ============================================
// LOGGING
// ============================================
void log_print(const char* msg);
void log_warn(const char* msg);
void log_error(const char* msg);
void log_debug(const char* msg);

#define LOG(msg) log_print(msg)
#define LOG_WARN(msg) log_warn(msg)
#define LOG_ERR(msg) log_error(msg)
#ifdef DEBUG
    #define LOG_DEBUG(msg) log_debug(msg)
#else
    #define LOG_DEBUG(msg)
#endif

#endif // DECKFLOW2D_MAIN_H
