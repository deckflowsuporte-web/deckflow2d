/**
 * @file main.c
 * @brief DECKFLOW2D Platformer Demo
 * 
 * A complete 2D platformer demonstrating the engine capabilities.
 */

#define DECKFLOW_MAIN
#include "deckflow2d.h"

// ============================================
// GAME CONSTANTS
// ============================================
#define PLAYER_SPEED 300.0f
#define PLAYER_JUMP 500.0f
#define GRAVITY 980.0f
#define TILE_SIZE 32

// ============================================
// GAME STATE
// ============================================
typedef struct {
    DFNode* player;
    Vector2 player_velocity;
    bool grounded;
    bool facing_right;
    int coins_collected;
    int total_coins;
} GameState;

static GameState g_game;

// ============================================
// LEVEL DATA
// ============================================
// 0 = empty, 1 = ground, 2 = platform, 3 = coin, 4 = spike
static const int g_level[] = {
    // 30 columns x 20 rows
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,
    0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
};
static const int LEVEL_W = 30;
static const int LEVEL_H = 20;

// ============================================
// TEXTURES
// ============================================
static Texture2D* g_tex_player;
static Texture2D* g_tex_tiles;
static Texture2D* g_tex_coin;

// ============================================
// SCENE NODES
// ============================================
static DFNode* g_level_root;
static DFNode* g_coins_root;
static DFNode* g_player_node;

// ============================================
// LEVEL GENERATION
// ============================================
static void create_level(DFSceneTree* scene) {
    g_level_root = node_create("Level", NODE_TYPE_NODE2D);
    node_add_child(scene_get_root(scene), g_level_root);
    
    // Create tile nodes
    for (int y = 0; y < LEVEL_H; y++) {
        for (int x = 0; x < LEVEL_W; x++) {
            int tile = g_level[y * LEVEL_W + x];
            if (tile == 0) continue;
            
            Vector2 pos = vec2((float)x * TILE_SIZE + TILE_SIZE/2,
                              (float)y * TILE_SIZE + TILE_SIZE/2);
            
            DFNode* tile_node = node_create("Tile", NODE_TYPE_SPRITE);
            node_set_position(tile_node, pos);
            
            if (tile == 1 || tile == 2) {
                // Solid tiles - create physics body
                DFBody* body = body_create(BODY_TYPE_STATIC, pos);
                body_set_shape(body, shape_create_rect(vec2(TILE_SIZE/2, TILE_SIZE/2)));
                world_add_body(engine_get_singleton()->physics, body);
                body->node = tile_node;
            }
            
            node_add_child(g_level_root, tile_node);
        }
    }
    
    // Count coins
    g_game.total_coins = 0;
    for (int i = 0; i < LEVEL_W * LEVEL_H; i++) {
        if (g_level[i] == 3) g_game.total_coins++;
    }
    g_game.coins_collected = 0;
}

static void create_player(DFSceneTree* scene) {
    g_player_node = node_create("Player", NODE_TYPE_RIGID_BODY2D);
    node_set_position(g_player_node, vec2(100, 400));
    node_add_child(scene_get_root(scene), g_player_node);
    
    // Create physics body
    DFBody* body = body_create(BODY_TYPE_DYNAMIC, vec2(100, 400));
    body_set_shape(body, shape_create_rect(vec2(16, 24)));
    body_set_mass(body, 1.0f);
    body_set_gravity_scale(body, 1.0f);
    body_set_friction(body, 0.0f);
    world_add_body(engine_get_singleton()->physics, body);
    body->node = g_player_node;
    
    g_game.player = g_player_node;
    g_game.player_velocity = vec2_zero();
    g_game.grounded = false;
    g_game.facing_right = true;
}

// ============================================
// GAME UPDATE
// ============================================
static void game_update(float delta) {
    DFEngine* engine = engine_get_singleton();
    
    // Input handling
    bool left = input_is_action_pressed("left");
    bool right = input_is_action_pressed("right");
    bool jump = input_is_action_pressed("jump");
    
    // Horizontal movement
    if (left) {
        g_game.player_velocity.x = -PLAYER_SPEED;
        g_game.facing_right = false;
    } else if (right) {
        g_game.player_velocity.x = PLAYER_SPEED;
        g_game.facing_right = true;
    } else {
        g_game.player_velocity.x *= 0.8f;
    }
    
    // Jump
    if (jump && g_game.grounded) {
        g_game.player_velocity.y = -PLAYER_JUMP;
        g_game.grounded = false;
    }
    
    // Gravity
    g_game.player_velocity.y += GRAVITY * delta;
    
    // Clamp velocity
    if (g_game.player_velocity.y > 800) g_game.player_velocity.y = 800;
    
    // Apply to physics body
    DFBody* body = (DFBody*)g_player_node->user_data;
    if (body) {
        body_set_velocity(body, g_game.player_velocity);
    }
    
    // Update physics
    world_update(engine->physics, delta);
    
    // Get position from body
    if (body) {
        node_set_position(g_player_node, body_get_position(body));
        g_game.player_velocity = body_get_velocity(body);
        
        // Ground check
        Vector2 pos = body_get_position(body);
        int tile_y = (int)(pos.y / TILE_SIZE) + 1;
        int tile_x = (int)(pos.x / TILE_SIZE);
        
        if (tile_y < LEVEL_H && tile_x >= 0 && tile_x < LEVEL_W) {
            int tile = g_level[tile_y * LEVEL_W + tile_x];
            if (tile == 1 || tile == 2) {
                g_game.grounded = true;
            }
        }
        
        // Fall death
        if (pos.y > LEVEL_H * TILE_SIZE) {
            // Respawn
            body_set_transform(body, vec2(100, 400), 0);
            body_set_velocity(body, vec2_zero());
            g_game.player_velocity = vec2_zero();
        }
    }
    
    // Coin collection
    Vector2 player_pos = node_get_position(g_player_node);
    for (int y = 0; y < LEVEL_H; y++) {
        for (int x = 0; x < LEVEL_W; x++) {
            if (g_level[y * LEVEL_W + x] == 3) {
                Vector2 coin_pos = vec2((float)x * TILE_SIZE + TILE_SIZE/2,
                                       (float)y * TILE_SIZE + TILE_SIZE/2);
                float dist = vec2_distance(player_pos, coin_pos);
                if (dist < 24) {
                    // Collect coin
                    g_level[y * LEVEL_W + x] = 0;
                    g_game.coins_collected++;
                    printf("[Game] Coin collected! %d/%d\n", 
                           g_game.coins_collected, g_game.total_coins);
                    
                    // Play sound
                    // audio_server_play_sfx(engine->audio, "coin.wav", 1.0f);
                }
            }
        }
    }
    
    // Check win
    if (g_game.coins_collected >= g_game.total_coins) {
        printf("[Game] YOU WIN!\n");
        // Show victory screen
    }
}

// ============================================
// RENDER
// ============================================
static void game_render(DFRenderer* renderer) {
    DFEngine* engine = engine_get_singleton();
    
    // Clear
    renderer_clear(renderer, color_rgb(0.3f, 0.5f, 1.0f)); // Sky blue
    
    // Draw level
    for (int y = 0; y < LEVEL_H; y++) {
        for (int x = 0; x < LEVEL_W; x++) {
            int tile = g_level[y * LEVEL_W + x];
            if (tile == 0) continue;
            
            Vector2 pos = vec2((float)x * TILE_SIZE,
                              (float)y * TILE_SIZE);
            Rect2 dst = rect2_vec(pos, vec2(TILE_SIZE, TILE_SIZE));
            
            Color col = COLOR_WHITE;
            if (tile == 1) col = color_rgb(0.4f, 0.25f, 0.15f); // Ground
            if (tile == 2) col = color_rgb(0.5f, 0.35f, 0.2f);   // Platform
            if (tile == 3) col = color_rgb(1.0f, 0.85f, 0.0f);  // Coin
            
            renderer_draw_rect(renderer, dst, col, true, 0);
        }
    }
    
    // Draw player
    Vector2 player_pos = node_get_position(g_player_node);
    Rect2 player_rect = rect2(player_pos.x - 16, player_pos.y - 24, 32, 48);
    Color player_color = color_rgb(0.3f, 0.8f, 0.4f);
    
    // Flip based on direction
    renderer_set_modulate(renderer, player_color);
    renderer_draw_rect(renderer, player_rect, player_color, true, 0);
    
    // Draw eyes
    Color eye_color = COLOR_WHITE;
    float eye_x = g_game.facing_right ? player_pos.x - 4 : player_pos.x + 4;
    renderer_draw_circle(renderer, vec2(eye_x, player_pos.y - 10), 4, eye_color, true);
    renderer_draw_circle(renderer, vec2(eye_x + 10, player_pos.y - 10), 4, eye_color, true);
    
    renderer_set_modulate(renderer, COLOR_WHITE);
    
    // Draw UI
    char buf[64];
    snprintf(buf, sizeof(buf), "Coins: %d/%d", g_game.coins_collected, g_game.total_coins);
    renderer_draw_text(renderer, NULL, buf, vec2(10, 10), COLOR_WHITE);
}

// ============================================
// MAIN ENTRY
// ============================================
int deckflow_main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    
    printf("========================================\n");
    printf("    DECKFLOW2D Platformer Demo\n");
    printf("========================================\n\n");
    
    // Initialize engine
    engine_init();
    DFEngine* engine = engine_get_singleton();
    
    // Setup input
    input_map_action("left", KEY_A);
    input_map_action("left", KEY_LEFT);
    input_map_action("right", KEY_D);
    input_map_action("right", KEY_RIGHT);
    input_map_action("jump", KEY_SPACE);
    input_map_action("jump", KEY_UP);
    
    // Create scene
    DFSceneTree* scene = engine->scene;
    create_level(scene);
    create_player(scene);
    
    printf("Controls:\n");
    printf("  A/D or Arrow Keys - Move\n");
    printf("  Space/Up - Jump\n");
    printf("  Collect all coins!\n\n");
    
    // Main loop
    while (engine->running) {
        // Process input
        input_server_update(engine->delta);
        
        // Update game logic
        game_update(engine->delta);
        
        // Render
        renderer_begin(engine->renderer);
        game_render(engine->renderer);
        renderer_end(engine->renderer);
        renderer_present(engine->renderer);
        
        // Frame timing (handled by platform)
    }
    
    engine_finish();
    return 0;
}
