/**
 * @file types.h
 * @brief Core types for DECKFLOW2D
 */

#ifndef DECKFLOW2D_TYPES_H
#define DECKFLOW2D_TYPES_H

#include "defs.h"

// ============================================
// OBJECT
// ============================================
typedef struct DFObject {
    uint32_t id;
    const char* class_name;
    int ref_count;
} DFObject;

// ============================================
// STRING
// ============================================
typedef struct {
    char* data;
    size_t length;
    size_t capacity;
} String;

String* string_create(void);
String* string_create_from(const char* str);
void string_destroy(String* s);
void string_append(String* s, const char* str);
void string_append_char(String* s, char c);

// ============================================
// VARIANT
// ============================================
typedef enum {
    VAR_TYPE_NIL,
    VAR_TYPE_BOOL,
    VAR_TYPE_INT,
    VAR_TYPE_FLOAT,
    VAR_TYPE_STRING,
    VAR_TYPE_VECTOR2,
    VAR_TYPE_RECT2,
    VAR_TYPE_COLOR,
    VAR_TYPE_NODE_PATH,
    VAR_TYPE_OBJECT,
} VariantType;

typedef struct {
    VariantType type;
    union {
        bool v_bool;
        int64_t v_int;
        double v_float;
        String* v_string;
        void* v_object;
    } value;
} Variant;

// ============================================
// VECTOR2
// ============================================
typedef struct {
    float x;
    float y;
} Vector2;

static inline Vector2 vec2(float x, float y) {
    Vector2 v = {x, y};
    return v;
}

static inline Vector2 vec2_zero(void) { return vec2(0, 0); }
static inline Vector2 vec2_one(void) { return vec2(1, 1); }
static inline Vector2 vec2_up(void) { return vec2(0, 1); }
static inline Vector2 vec2_down(void) { return vec2(0, -1); }
static inline Vector2 vec2_left(void) { return vec2(-1, 0); }
static inline Vector2 vec2_right(void) { return vec2(1, 0); }

static inline Vector2 vec2_add(Vector2 a, Vector2 b) { return vec2(a.x + b.x, a.y + b.y); }
static inline Vector2 vec2_sub(Vector2 a, Vector2 b) { return vec2(a.x - b.x, a.y - b.y); }
static inline Vector2 vec2_mul(Vector2 v, float s) { return vec2(v.x * s, v.y * s); }
static inline Vector2 vec2_div(Vector2 v, float s) { return vec2(v.x / s, v.y / s); }

static inline float vec2_dot(Vector2 a, Vector2 b) { return a.x * b.x + a.y * b.y; }
static inline float vec2_cross(Vector2 a, Vector2 b) { return a.x * b.y - a.y * b.x; }
static inline float vec2_length(Vector2 v) { return sqrtf(v.x * v.x + v.y * v.y); }
static inline float vec2_length_squared(Vector2 v) { return v.x * v.x + v.y * v.y; }
static inline Vector2 vec2_normalized(Vector2 v) { 
    float len = vec2_length(v); 
    return len > 0.0001f ? vec2_div(v, len) : vec2_zero(); 
}
static inline Vector2 vec2_normalize(Vector2* v) {
    float len = vec2_length(*v);
    if (len > 0.0001f) {
        v->x /= len;
        v->y /= len;
    }
    return *v;
}

static inline float vec2_distance(Vector2 a, Vector2 b) { return vec2_length(vec2_sub(b, a)); }
static inline float vec2_distance_to(Vector2 a, Vector2 b) { return vec2_distance(a, b); }
static inline float vec2_angle(Vector2 v) { return atan2f(v.y, v.x); }
static inline Vector2 vec2_rotated(Vector2 v, float angle) {
    float c = cosf(angle);
    float s = sinf(angle);
    return vec2(v.x * c - v.y * s, v.x * s + v.y * c);
}
static inline Vector2 vec2_lerp(Vector2 a, Vector2 b, float t) {
    return vec2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}
static inline Vector2 vec2_clamp(Vector2 v, Vector2 min, Vector2 max) {
    return vec2(
        v.x < min.x ? min.x : (v.x > max.x ? max.x : v.x),
        v.y < min.y ? min.y : (v.y > max.y ? max.y : v.y)
    );
}
static inline Vector2 vec2_abs(Vector2 v) { return vec2(fabsf(v.x), fabsf(v.y)); }
static inline Vector2 vec2_floor(Vector2 v) { return vec2(floorf(v.x), floorf(v.y)); }
static inline Vector2 vec2_ceil(Vector2 v) { return vec2(ceilf(v.x), ceilf(v.y)); }
static inline Vector2 vec2_round(Vector2 v) { return vec2(roundf(v.x), roundf(v.y)); }
static inline bool vec2_equal(Vector2 a, Vector2 b) { return a.x == b.x && a.y == b.y; }
static inline bool vec2_equal_approx(Vector2 a, Vector2 b) {
    float diff = fabsf(a.x - b.x) + fabsf(a.y - b.y);
    return diff < 0.0001f;
}

// ============================================
// RECT2
// ============================================
typedef struct {
    Vector2 position;
    Vector2 size;
} Rect2;

static inline Rect2 rect2(float x, float y, float w, float h) {
    Rect2 r = { {x, y}, {w, h} };
    return r;
}
static inline Rect2 rect2_vec(Vector2 pos, Vector2 size) {
    Rect2 r = { pos, size };
    return r;
}
static inline bool rect2_intersects(Rect2 a, Rect2 b);
static inline bool rect2_intersects_point(Rect2 r, Vector2 p);
static inline Rect2 rect2_intersection(Rect2 a, Rect2 b);
static inline Rect2 rect2_union(Rect2 a, Rect2 b);

// ============================================
// TRANSFORM2D
// ============================================
typedef struct {
    Vector2 x_axis;    // (cos, sin)
    Vector2 y_axis;    // (-sin, cos)
    Vector2 origin;
} Transform2D;

static inline Transform2D transform2d_identity(void) {
    Transform2D t = { {1, 0}, {0, 1}, {0, 0} };
    return t;
}
static inline Transform2D transform2d_translation(Vector2 ofs) {
    Transform2D t = { {1, 0}, {0, 1}, ofs };
    return t;
}
static inline Transform2D transform2d_rotation(float angle) {
    Transform2D t = { {cosf(angle), sinf(angle)}, {-sinf(angle), cosf(angle)}, {0, 0} };
    return t;
}
static inline Transform2D transform2d_scaled(Vector2 scale) {
    Transform2D t = { {scale.x, 0}, {0, scale.y}, {0, 0} };
    return t;
}
static inline Vector2 transform2d_xform(Vector2 v, Transform2D t) {
    return vec2(
        t.x_axis.x * v.x + t.y_axis.x * v.y + t.origin.x,
        t.x_axis.y * v.x + t.y_axis.y * v.y + t.origin.y
    );
}
static inline Vector2 transform2d_xform_inv(Vector2 v, Transform2D t) {
    Vector2 res = vec2_sub(vec2_sub(v, t.origin), vec2_zero());
    return vec2(
        t.x_axis.x * res.x + t.x_axis.y * res.y,
        t.y_axis.x * res.x + t.y_axis.y * res.y
    );
}
static inline Transform2D transform2d_concat(Transform2D a, Transform2D b) {
    Transform2D t = {
        transform2d_xform(a.x_axis, b),
        transform2d_xform(a.y_axis, b),
        transform2d_xform(a.origin, b)
    };
    return t;
}

// ============================================
// COLOR
// ============================================
typedef struct {
    float r, g, b, a;
} Color;

static inline Color color_rgb(float r, float g, float b) { Color c = {r, g, b, 1.0f}; return c; }
static inline Color color_rgba(float r, float g, float b, float a) { Color c = {r, g, b, a}; return c; }
static inline Color color_html(const char* hex) {
    // Parse hex string like "#FF0000" or "FF0000"
    int r = 255, g = 255, b = 255, a = 255;
    if (hex[0] == '#') hex++;
    sscanf(hex, "%2x%2x%2x", &r, &g, &b);
    return color_rgba(r/255.0f, g/255.0f, b/255.0f, 1.0f);
}

static inline Color color_lerp(Color a, Color b, float t) {
    return color_rgba(
        a.r + (b.r - a.r) * t,
        a.g + (b.g - a.g) * t,
        a.b + (b.b - a.b) * t,
        a.a + (b.a - a.a) * t
    );
}

// Common colors
#define COLOR_WHITE      color_rgb(1, 1, 1)
#define COLOR_BLACK      color_rgb(0, 0, 0)
#define COLOR_RED        color_rgb(1, 0, 0)
#define COLOR_GREEN      color_rgb(0, 1, 0)
#define COLOR_BLUE       color_rgb(0, 0, 1)
#define COLOR_YELLOW     color_rgb(1, 1, 0)
#define COLOR_CYAN       color_rgb(0, 1, 1)
#define COLOR_MAGENTA    color_rgb(1, 0, 1)
#define COLOR_GRAY       color_rgb(0.5f, 0.5f, 0.5f)
#define COLOR_ORANGE     color_rgb(1, 0.5f, 0)

// ============================================
// NODE PATH
// ============================================
typedef struct {
    String* path;
    String* property;
} NodePath;

#endif // DECKFLOW2D_TYPES_H
