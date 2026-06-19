/**
 * @file renderer.h
 * @brief DECKFLOW2D 2D Renderer
 * 
 * Canvas-based rendering system for 2D graphics.
 */

#ifndef DECKFLOW2D_RENDERER_H
#define DECKFLOW2D_RENDERER_H

#include "../core/types.h"
#include "../core/defs.h"
#include "../scene/node.h"

// ============================================
// RENDERER CONTEXT
// ============================================
typedef enum {
    RENDERER_SOFTWARE,    // Software rendering
    RENDERER_OPENGL_ES2,   // OpenGL ES 2.0
    RENDERER_VULKAN,       // Vulkan
    RENDERER_DIRECTX,      // Direct3D 11
} RendererBackend;

// ============================================
// TEXTURE
// ============================================
typedef struct {
    uint32_t id;
    int width;
    int height;
    int format;
    bool has_mipmaps;
    uint32_t flags;
    void* gpu_handle;  // Platform specific
} Texture2D;

Texture2D* texture_create(int width, int height);
Texture2D* texture_create_from_file(const char* path);
void texture_free(Texture2D* tex);
void texture_bind(Texture2D* tex, int slot);

// ============================================
// FONT
// ============================================
typedef struct DFFont {
    uint32_t id;
    void* data;  // FreeType face or atlas
} DFFont;

DFFont* font_load(const char* path, float size);
void font_free(DFFont* font);
Vector2 font_draw_string(DFFont* font, const char* text, Vector2 pos, Color col);

// ============================================
// SPRITE FRAME
// ============================================
typedef struct {
    Texture2D* texture;
    Rect2 region;       // Region in texture (0,0,w,h = whole texture)
    Vector2 offset;     // Center offset
    bool flip_h;
    bool flip_v;
} SpriteFrame;

// ============================================
// ANIMATED SPRITE
// ============================================
typedef struct {
    Texture2D* spritesheet;
    int frame_width;
    int frame_height;
    int frame_count;
    float fps;
    
    int current_frame;
    float frame_time;
    
    bool playing;
    bool flipped_h;
    bool flipped_v;
} AnimatedSprite;

AnimatedSprite* animsprite_create(Texture2D* sheet, int frame_w, int frame_h, int frames);
void animsprite_free(AnimatedSprite* anim);
void animsprite_play(AnimatedSprite* anim);
void animsprite_stop(AnimatedSprite* anim);
void animsprite_set_frame(AnimatedSprite* anim, int frame);
void animsprite_update(AnimatedSprite* anim, float delta);

// ============================================
// PARTICLES
// ============================================
#define MAX_PARTICLES 5000

typedef struct {
    Vector2 position;
    Vector2 velocity;
    Color color_start;
    Color color_end;
    float life;
    float lifetime;
    float size;
    float size_end;
    float rotation;
    float rotation_speed;
    float gravity_scale;
} Particle;

typedef struct DFParticleSystem {
    Particle particles[MAX_PARTICLES];
    int count;
    int max_particles;
    
    // Emitter settings
    Vector2 position;
    float emission_rate;
    float lifetime_min;
    float lifetime_max;
    float speed_min;
    float speed_max;
    float direction_min;
    float direction_max;
    float spread;
    Color color;
    float size_min;
    float size_max;
    
    bool emitting;
    float emit_timer;
    
} DFParticleSystem;

DFParticleSystem* particles_create(int max_count);
void particles_free(DFParticleSystem* ps);
void particles_set_emitting(DFParticleSystem* ps, bool emit);
void particles_emit(DFParticleSystem* ps, Vector2 pos);
void particles_update(DFParticleSystem* ps, float delta);
void particles_draw(DFParticleSystem* ps);

// ============================================
// TILE MAP
// ============================================
typedef struct {
    int* tiles;         // Tile indices
    int width;
    int height;
    int tile_width;
    int tile_height;
    Texture2D* tileset;
} TileMap;

TileMap* tilemap_create(int w, int h, int tile_w, int tile_h);
void tilemap_free(TileMap* tm);
void tilemap_set_tile(TileMap* tm, int x, int y, int tile_index);
int tilemap_get_tile(TileMap* tm, int x, int y);
void tilemap_set_tileset(TileMap* tm, Texture2D* tileset);
Rect2 tilemap_get_tile_rect(TileMap* tm, int x, int y);

// ============================================
// RENDER COMMANDS
// ============================================
typedef enum {
    CMD_NONE,
    CMD_DRAW_SPRITE,
    CMD_DRAW_RECT,
    CMD_DRAW_CIRCLE,
    CMD_DRAW_LINE,
    CMD_DRAW_TEXT,
    CMD_DRAW_TILEMAP,
    CMD_DRAW_PARTICLES,
    CMD_SET_TRANSFORM,
    CMD_SET_COLOR,
    CMD_PUSH_CLIP,
    CMD_POP_CLIP,
} RenderCommandType;

typedef struct {
    RenderCommandType type;
    Transform2D transform;
    Color modulate;
    
    // Sprite
    Texture2D* texture;
    Rect2 src_rect;
    Rect2 dst_rect;
    float rotation;
    
    // Primitive
    Vector2 p1, p2, p3;
    Color color;
    float width;
    
    // Text
    const char* text;
    DFFont* font;
    Vector2 pos;
    
} RenderCommand;

// ============================================
// RENDERER
// ============================================
typedef struct DFRenderer {
    void* window;
    void* context;
    RendererBackend backend;
    
    int width;
    int height;
    
    // Viewport
    Rect2 viewport_rect;
    Transform2D viewport_transform;
    
    // Camera
    Vector2 camera_position;
    float camera_rotation;
    float camera_zoom;
    
    // Canvas
    Transform2D canvas_transform;
    Color modulate;
    int z_index_min;
    int z_index_max;
    
    // Render target
    Texture2D* target;
    
    // Command buffer
    RenderCommand* commands;
    int command_count;
    int command_capacity;
    
} DFRenderer;

// Initialize renderer
DFRenderer* renderer_create(void* window, int width, int height, RendererBackend backend);
void renderer_free(DFRenderer* renderer);

// Begin/End frame
void renderer_begin(DFRenderer* renderer);
void renderer_end(DFRenderer* renderer);
void renderer_present(DFRenderer* renderer);

// Clear
void renderer_clear(DFRenderer* renderer, Color color);

// Draw primitives
void renderer_draw_sprite(DFRenderer* r, Texture2D* tex, Rect2 dst, Rect2 src, Color modulate);
void renderer_draw_rect(DFRenderer* r, Rect2 rect, Color color, bool filled, float width);
void renderer_draw_circle(DFRenderer* r, Vector2 center, float radius, Color color, bool filled);
void renderer_draw_line(DFRenderer* r, Vector2 from, Vector2 to, Color color, float width);
void renderer_draw_polygon(DFRenderer* r, Vector2* points, int count, Color color);
void renderer_draw_text(DFRenderer* r, DFFont* font, const char* text, Vector2 pos, Color color);

// Transform
void renderer_set_transform(DFRenderer* r, Transform2D transform);
void renderer_set_camera(DFRenderer* r, Vector2 pos, float rot, float zoom);
void renderer_set_modulate(DFRenderer* r, Color color);

// Clip
void renderer_push_clip(DFRenderer* r, Rect2 rect);
void renderer_pop_clip(DFRenderer* r);

// Render node
void renderer_render_node(DFRenderer* renderer, DFNode* node);

// ============================================
// SHADERS
// ============================================
typedef struct DFShader {
    uint32_t id;
    void* native_shader;
} DFShader;

DFShader* shader_load(const char* vert_path, const char* frag_path);
void shader_free(DFShader* shader);
void shader_bind(DFShader* shader);
void shader_set_uniform(DFShader* shader, const char* name, void* value);

// ============================================
// MATERIAL
// ============================================
typedef struct {
    DFShader* shader;
    Texture2D* texture;
    Color modulate;
    int blend_mode;
    int cull_mode;
    bool flip_h;
    bool flip_v;
} DFMaterial;

DFMaterial* material_create(void);
void material_free(DFMaterial* mat);
void material_set_shader(DFMaterial* mat, DFShader* shader);
void material_set_texture(DFMaterial* mat, Texture2D* tex);
void material_set_modulate(DFMaterial* mat, Color color);

#endif // DECKFLOW2D_RENDERER_H
