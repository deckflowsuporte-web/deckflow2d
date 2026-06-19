/**
 * @file physics.h
 * @brief DECKFLOW2D Physics Engine
 * 
 * Box2D-based 2D physics system.
 */

#ifndef DECKFLOW2D_PHYSICS_H
#define DECKFLOW2D_PHYSICS_H

#include "../core/types.h"
#include "../core/defs.h"
#include "../scene/node.h"

// ============================================
// PHYSICS COMMON
// ============================================
#define PHYSICS_QUERY_MAX 32

typedef struct {
    Vector2 from;
    Vector2 to;
} RayCast;

typedef struct {
    Vector2 point;
    Vector2 normal;
    float fraction;
    int collider_id;
    void* collider;
} RayCastResult;

// ============================================
// BODY TYPES
// ============================================
typedef enum {
    BODY_TYPE_STATIC,     // Zero velocity, doesn't move
    BODY_TYPE_KINEMATIC, // Velocity set by code, no forces
    BODY_TYPE_DYNAMIC,   // Fully simulated
    BODY_TYPE_RIGID,      // Same as dynamic
} BodyType;

// ============================================
// SHAPES
// ============================================
typedef enum {
    SHAPE_CIRCLE,
    SHAPE_RECTANGLE,
    SHAPE_CONVEX_POLYGON,
    SHAPE_SEGMENT,
    SHAPE_POINT,
} ShapeType;

typedef struct DFShape {
    ShapeType type;
    void* impl;  // Box2D shape
    
    // Circle
    float circle_radius;
    Vector2 circle_center;
    
    // Rectangle
    Vector2 rect_half_extents;
    
    // Segment
    Vector2 segment_a;
    Vector2 segment_b;
    float segment_thickness;
    
} DFShape;

// Shape functions
DFShape* shape_create_circle(float radius, Vector2 center);
DFShape* shape_create_rect(Vector2 half_extents);
DFShape* shape_create_segment(Vector2 a, Vector2 b, float thickness);
void shape_free(DFShape* shape);

// ============================================
// BODY
// ============================================
typedef struct DFBody {
    uint32_t id;
    const char* name;
    BodyType type;
    DFShape* shape;
    
    // Transform
    Vector2 position;
    float rotation;
    
    // Dynamics
    Vector2 velocity;
    float angular_velocity;
    Vector2 linear_damp;
    float angular_damp;
    
    // Mass
    float mass;
    float inertia;
    float friction;
    float restitution;
    float gravity_scale;
    
    // State
    bool sleeping;
    bool active;
    bool fixed_rotation;
    
    // Collision
    int layer;
    int mask;
    void* user_data;
    
    // Node reference
    DFNode* node;
    
    // World reference
    struct DFWorld* world;
    
} DFBody;

// Body functions
DFBody* body_create(BodyType type, Vector2 position);
void body_free(DFBody* body);

void body_set_shape(DFBody* body, DFShape* shape);
void body_set_transform(DFBody* body, Vector2 pos, float rot);
void body_set_velocity(DFBody* body, Vector2 vel);
void body_set_angular_velocity(DFBody* body, float ang_vel);
void body_set_mass(DFBody* body, float mass);
void body_set_friction(DFBody* body, float friction);
void body_set_restitution(DFBody* body, float restitution);
void body_set_gravity_scale(DFBody* body, float scale);
void body_set_linear_damp(DFBody* body, float damp);
void body_set_angular_damp(DFBody* body, float damp);
void body_set_layer(DFBody* body, int layer);
void body_set_mask(DFBody* body, int mask);
void body_set_fixed_rotation(DFBody* body, bool fixed);

Vector2 body_get_position(DFBody* body);
float body_get_rotation(DFBody* body);
Vector2 body_get_velocity(DFBody* body);
float body_get_angular_velocity(DFBody* body);

void body_apply_force(DFBody* body, Vector2 force, Vector2 at);
void body_apply_impulse(DFBody* body, Vector2 impulse, Vector2 at);
void body_apply_torque(DFBody* body, float torque);
void body_apply_torque_impulse(DFBody* body, float impulse);

void body_set_active(DFBody* body, bool active);
void body_put_to_sleep(DFBody* body);
void body_wake_up(DFBody* body);

// ============================================
// AREA (Detection)
// ============================================
typedef struct DFArea {
    uint32_t id;
    const char* name;
    DFShape* shape;
    Vector2 position;
    int layer;
    int mask;
    
    // Callbacks
    void (*on_body_enter)(struct DFArea* area, DFBody* body);
    void (*on_body_exit)(struct DFArea* area, DFBody* body);
    
    // Monitored bodies
    DFBody* monitored_bodies[32];
    int monitored_count;
    
} DFArea;

DFArea* area_create(void);
void area_free(DFArea* area);
void area_set_shape(DFArea* area, DFShape* shape);
void area_set_position(DFArea* area, Vector2 pos);
void area_set_layer(DFArea* area, int layer);
void area_set_mask(DFArea* area, int mask);

// ============================================
// JOINT
// ============================================
typedef enum {
    JOINT_PIN,
    JOINT_SLIDER,
    JOINT_DISTANCE,
    JOINT_REVOLUTE,
    JOINT_PRISMATIC,
    JOINT_GEAR,
    JOINT_MOUSE,
    JOINT_WELD,
    JOINT_ROPE,
} JointType;

typedef struct DFJoint {
    JointType type;
    DFBody* body_a;
    DFBody* body_b;
    bool collide_connected;
    void* impl;
} DFJoint;

DFJoint* joint_create_pin(DFBody* a, DFBody* b, Vector2 anchor_a, Vector2 anchor_b);
DFJoint* joint_create_distance(DFBody* a, DFBody* b, Vector2 anchor_a, Vector2 anchor_b, float length);
DFJoint* joint_create_rope(DFBody* a, DFBody* b, Vector2 anchor_a, Vector2 anchor_b, float max_length);
void joint_free(DFJoint* joint);

// ============================================
// WORLD
// ============================================
typedef struct DFWorld {
    Vector2 gravity;
    int velocity_iterations;
    int position_iterations;
    
    // Bodies
    DFBody** bodies;
    int body_count;
    int body_capacity;
    
    // Areas
    DFArea** areas;
    int area_count;
    int area_capacity;
    
    // Joints
    DFJoint** joints;
    int joint_count;
    int joint_capacity;
    
    // Broadphase
    void* broadphase;
    
    // Contact buffer
    struct {
        DFBody* a;
        DFBody* b;
    } contacts[256];
    int contact_count;
    
} DFWorld;

// World functions
DFWorld* world_create(Vector2 gravity);
void world_free(DFWorld* world);

void world_add_body(DFWorld* world, DFBody* body);
void world_remove_body(DFWorld* world, DFBody* body);
void world_add_area(DFWorld* world, DFArea* area);
void world_remove_area(DFWorld* world, DFArea* area);
void world_add_joint(DFWorld* world, DFJoint* joint);
void world_remove_joint(DFWorld* world, DFJoint* joint);

void world_step(DFWorld* world, float delta);
void world_update(DFWorld* world, float delta);

// Queries
bool world_raycast(DFWorld* world, RayCast ray, RayCastResult* result);
int world_overlap_point(DFWorld* world, Vector2 point, DFBody** results, int max_results);
int world_overlap_area(DFWorld* world, DFArea* area, DFBody** results, int max_results);

// ============================================
// SHAPE QUERIES
// ============================================
bool shape_collides(DFShape* a, Transform2D ta, DFShape* b, Transform2D tb);
bool shape_contains_point(DFShape* shape, Transform2D transform, Vector2 point);

#endif // DECKFLOW2D_PHYSICS_H
