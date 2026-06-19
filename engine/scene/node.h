/**
 * @file node.h
 * @brief DECKFLOW2D Node System - Core of the engine
 * 
 * Inspired by Godot's node system.
 */

#ifndef DECKFLOW2D_NODE_H
#define DECKFLOW2D_NODE_H

#include "../core/types.h"
#include "../core/defs.h"

// ============================================
// NODE TYPE
// ============================================
typedef enum {
    NODE_TYPE_SPATIAL,      // Base 2D node
    NODE_TYPE_NODE2D,       // 2D transform node
    NODE_TYPE_SPRITE,       // Sprite node
    NODE_TYPE_LABEL,        // Text label
    NODE_TYPE_RIGID_BODY2D, // Physics body
    NODE_TYPE_STATIC_BODY2D, // Static physics
    NODE_TYPE_AREA2D,       // Area for detection
    NODE_TYPE_TILE_MAP,     // Tile map
    NODE_TYPE_CAMERA2D,     // 2D camera
    NODE_TYPE_CONTROL,       // UI control
    NODE_TYPE_TIMER,        // Timer node
    NODE_TYPE_SPAWNER,      // Object spawner
    NODE_TYPE_SCRIPT,       // Script holder
    NODE_TYPE_COUNT
} NodeType;

static inline const char* node_type_get_name(NodeType type) {
    static const char* names[] = {
        "Spatial", "Node2D", "Sprite", "Label",
        "RigidBody2D", "StaticBody2D", "Area2D",
        "TileMap", "Camera2D", "Control",
        "Timer", "Spawner", "Script"
    };
    return names[type];
}

// ============================================
// NODE FLAGS
// ============================================
typedef enum {
    NODE_FLAG_PAUSED = 1 << 0,
    NODE_FLAG_PROCESSING = 1 << 1,
    NODE_FLAG_PHYSICS_PROCESSING = 1 << 2,
    NODE_FLAG_INPUT_ENABLED = 1 << 3,
    NODE_FLAG_VISIBLE = 1 << 4,
} NodeFlags;

// ============================================
// NODE CALLBACKS
// ============================================
typedef void (*NodeCallback)(void* node);
typedef bool (*NodeInputCallback)(void* node, const char* event);
typedef void (*NodeProcessCallback)(void* node, float delta);
typedef void (*NodePhysicsCallback)(void* node, float delta);

// ============================================
// NODE
// ============================================
typedef struct DFNode {
    // Identity
    uint32_t id;
    const char* name;
    NodeType type;
    uint32_t flags;
    
    // Hierarchy
    struct DFNode* parent;
    struct DFNode* first_child;
    struct DFNode* last_child;
    struct DFNode* prev_sibling;
    struct DFNode* next_sibling;
    int child_count;
    
    // Transform (for Node2D)
    Vector2 position;
    float rotation;
    Vector2 scale;
    Vector2 global_position;
    float global_rotation;
    
    // Z-index
    int z_index;
    
    // Callbacks
    NodeCallback on_ready;
    NodeCallback on_enter_tree;
    NodeCallback on_exit_tree;
    NodeCallback on_free;
    NodeProcessCallback on_process;
    NodePhysicsCallback on_physics_process;
    
    // User data
    void* user_data;
    void (*user_data_destructor)(void*);
    
    // Scene reference
    struct DFSceneTree* scene;
    
} DFNode;

// ============================================
// NODE FUNCTIONS
// ============================================

// Creation
DFNode* node_create(const char* name, NodeType type);
void node_free(DFNode* node);

// Hierarchy
void node_add_child(DFNode* parent, DFNode* child);
void node_remove_child(DFNode* parent, DFNode* child);
void node_remove_and_free_child(DFNode* parent, DFNode* child);
void node_remove_from_parent(DFNode* node);
int node_get_child_count(DFNode* node);
DFNode* node_get_child(DFNode* node, int index);
DFNode* node_get_node(DFNode* root, const char* path);
DFNode* node_get_parent(DFNode* node);
DFNode* node_get_owner(DFNode* node);

// Transform
void node_set_position(DFNode* node, Vector2 pos);
void node_set_rotation(DFNode* node, float rot);
void node_set_scale(DFNode* node, Vector2 scale);
void node_set_transform(DFNode* node, Vector2 pos, float rot, Vector2 scale);
Vector2 node_get_position(DFNode* node);
float node_get_rotation(DFNode* node);
Vector2 node_get_scale(DFNode* node);
Vector2 node_get_global_position(DFNode* node);
float node_get_global_rotation(DFNode* node);
Transform2D node_get_global_transform(DFNode* node);
Transform2D node_get_local_transform(DFNode* node);

// Flags
void node_set_flag(DFNode* node, NodeFlags flag);
void node_clear_flag(DFNode* node, NodeFlags flag);
bool node_has_flag(DFNode* node, NodeFlags flag);
void node_set_process(DFNode* node, bool enabled);
void node_set_physics_process(DFNode* node, bool enabled);
void node_set_paused(DFNode* node, bool paused);
void node_set_visible(DFNode* node, bool visible);

// Z-index
void node_set_z_index(DFNode* node, int z);
int node_get_z_index(DFNode* node);

// Name
void node_set_name(DFNode* node, const char* name);
const char* node_get_name(DFNode* node);

// Tree operations
void node_show(DFNode* node);
void node_hide(DFNode* node);
bool node_is_visible(DFNode* node);
void node_emit_signal(DFNode* node, const char* signal_name);

// ============================================
// SCENE TREE
// ============================================
typedef struct DFSceneTree {
    DFNode* root;
    DFNode* current;
    float time_scale;
    uint64_t frame;
    double elapsed;
    float physics_delta;
    
    // Main loop callbacks
    void (*idle_callback)(float);
    void (*physics_callback)(float);
    
} DFSceneTree;

// Scene tree functions
DFSceneTree* scene_tree_create(void);
void scene_tree_free(DFSceneTree* tree);
void scene_tree_set_root(DFSceneTree* tree, DFNode* root);
void scene_tree_main(DFSceneTree* tree, float delta);
void scene_tree_set_time_scale(DFSceneTree* tree, float scale);

// ============================================
// TREE ITERATION
// ============================================
typedef bool (*NodeVisitor)(DFNode* node, void* userdata);

// Traverse tree
void node_tree_traverse(DFNode* root, NodeVisitor visitor, void* userdata);
void node_tree_traverse_reverse(DFNode* root, NodeVisitor visitor, void* userdata);

// Get all children recursively
int node_get_all_children(DFNode* node, DFNode*** out_children);

#endif // DECKFLOW2D_NODE_H
