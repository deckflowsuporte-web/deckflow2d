/**
 * @file input.h
 * @brief DECKFLOW2D Input System
 * 
 * Handles keyboard, mouse, touch, and gamepad input.
 */

#ifndef DECKFLOW2D_INPUT_H
#define DECKFLOW2D_INPUT_H

#include "../core/types.h"
#include "../core/defs.h"

// ============================================
// KEY CODES
// ============================================
typedef enum {
    KEY_NONE = 0,
    KEY_ESCAPE,
    KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0,
    KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U, KEY_I, KEY_O, KEY_P,
    KEY_A, KEY_S, KEY_D, KEY_F, KEY_G, KEY_H, KEY_J, KEY_K, KEY_L,
    KEY_Z, KEY_X, KEY_C, KEY_V, KEY_B, KEY_N, KEY_M,
    KEY_SPACE,
    KEY_ENTER, KEY_SHIFT, KEY_CTRL, KEY_ALT, KEY_TAB,
    KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
    KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6,
    KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_F11, KEY_F12,
    KEY_COUNT
} KeyCode;

// ============================================
// MOUSE BUTTONS
// ============================================
typedef enum {
    MOUSE_BUTTON_NONE = 0,
    MOUSE_LEFT,
    MOUSE_RIGHT,
    MOUSE_MIDDLE,
    MOUSE_XBUTTON1,
    MOUSE_XBUTTON2,
    MOUSE_COUNT
} MouseButton;

// ============================================
// JOYSTICK/Gamepad
// ============================================
#define JOYSTICK_MAX 8
#define JOYSTICK_AXIS_MAX 8
#define JOYSTICK_BUTTON_MAX 32

typedef enum {
    JOY_BUTTON_A,
    JOY_BUTTON_B,
    JOY_BUTTON_X,
    JOY_BUTTON_Y,
    JOY_BUTTON_LB,
    JOY_BUTTON_RB,
    JOY_BUTTON_BACK,
    JOY_BUTTON_START,
    JOY_BUTTON_LEFT_STICK,
    JOY_BUTTON_RIGHT_STICK,
    JOY_BUTTON_UP,
    JOY_BUTTON_DOWN,
    JOY_BUTTON_LEFT,
    JOY_BUTTON_RIGHT,
    JOY_COUNT
} JoystickButton;

typedef enum {
    JOY_AXIS_LEFT_X,
    JOY_AXIS_LEFT_Y,
    JOY_AXIS_RIGHT_X,
    JOY_AXIS_RIGHT_Y,
    JOY_AXIS_TRIGGER_L,
    JOY_AXIS_TRIGGER_R,
    JOY_AXIS_COUNT
} JoystickAxis;

// ============================================
// TOUCH
// ============================================
#define MAX_TOUCH_POINTS 10

typedef struct {
    int id;
    Vector2 position;
    Vector2 last_position;
    Vector2 delta;
    bool pressed;
    bool just_pressed;
    bool just_released;
} TouchPoint;

// ============================================
// INPUT EVENTS
// ============================================
typedef enum {
    INPUT_NONE,
    INPUT_KEY_DOWN,
    INPUT_KEY_UP,
    INPUT_MOUSE_MOVE,
    INPUT_MOUSE_DOWN,
    INPUT_MOUSE_UP,
    INPUT_JOY_BTN_DOWN,
    INPUT_JOY_BTN_UP,
    INPUT_JOY_AXIS,
    INPUT_TOUCH_DOWN,
    INPUT_TOUCH_UP,
    INPUT_TOUCH_MOVE,
} InputEventType;

typedef struct {
    InputEventType type;
    union {
        struct { KeyCode key; } key_down;
        struct { KeyCode key; } key_up;
        struct { Vector2 pos; } mouse_move;
        struct { MouseButton btn; Vector2 pos; } mouse_down;
        struct { MouseButton btn; Vector2 pos; } mouse_up;
        struct { int joy_id; JoystickButton btn; } joy_btn_down;
        struct { int joy_id; JoystickButton btn; } joy_btn_up;
        struct { int joy_id; JoystickAxis axis; float value; } joy_axis;
        struct { int id; Vector2 pos; } touch_down;
        struct { int id; Vector2 pos; } touch_up;
        struct { int id; Vector2 pos; Vector2 delta; } touch_move;
    } data;
} InputEvent;

// ============================================
// INPUT MAP
// ============================================
typedef struct {
    const char* action;
    KeyCode key;
    MouseButton mouse_btn;
    JoystickButton joy_btn;
    bool joy_has_btn;
} InputAction;

#define MAX_INPUT_ACTIONS 64
#define MAX_INPUT_EVENTS 32

// ============================================
// INPUT SERVER
// ============================================
typedef struct DFInputServer {
    // Keyboard state
    bool key_state[KEY_COUNT];
    bool key_just_pressed[KEY_COUNT];
    bool key_just_released[KEY_COUNT];
    
    // Mouse state
    Vector2 mouse_position;
    Vector2 mouse_global_position;
    Vector2 mouse_motion;
    bool mouse_button_state[MOUSE_COUNT];
    bool mouse_button_just_pressed[MOUSE_COUNT];
    bool mouse_button_just_released[MOUSE_COUNT];
    float mouse_wheel;
    
    // Touch
    TouchPoint touch_points[MAX_TOUCH_POINTS];
    int touch_count;
    
    // Joystick
    struct {
        bool connected;
        bool button_state[JOY_COUNT];
        float axis_state[JOY_AXIS_COUNT];
    } joysticks[JOYSTICK_MAX];
    int joystick_count;
    
    // Input map
    InputAction actions[MAX_INPUT_ACTIONS];
    int action_count;
    
    // Event buffer
    InputEvent events[MAX_INPUT_EVENTS];
    int event_count;
    
    // UI capture
    bool ui_input_captured;
    DFNode* focus;
    
} DFInputServer;

// Singleton
DFInputServer* input_get_server(void);
void input_server_init(void);
void input_server_finish(void);
void input_server_update(float delta);

// Keyboard
bool input_is_key_pressed(KeyCode key);
bool input_is_key_just_pressed(KeyCode key);
bool input_is_key_just_released(KeyCode key);

// Mouse
Vector2 input_get_mouse_position(void);
Vector2 input_get_mouse_motion(void);
bool input_is_mouse_button_pressed(MouseButton btn);
bool input_is_mouse_button_just_pressed(MouseButton btn);
bool input_is_mouse_button_just_released(MouseButton btn);

// Touch
int input_get_touch_count(void);
const TouchPoint* input_get_touch(int index);
Vector2 input_get_touch_position(int id);

// Joystick
bool input_is_joystick_connected(int id);
bool input_is_joy_button_pressed(int joy_id, JoystickButton btn);
float input_get_joy_axis(int joy_id, JoystickAxis axis);
Vector2 input_get_joystick_left(int joy_id);
Vector2 input_get_joystick_right(int joy_id);
float input_get_joy_trigger_l(int joy_id);
float input_get_joy_trigger_r(int joy_id);

// Actions
void input_map_action(const char* action, KeyCode key);
void input_map_action_mouse(const char* action, MouseButton btn);
void input_map_action_joy(const char* action, JoystickButton btn);
void input_unmap_action(const char* action);

bool input_is_action_pressed(const char* action);
bool input_is_action_just_pressed(const char* action);
bool input_is_action_just_released(const char* action);

// Events
void input_parse_event(InputEvent* event);
void input_flush_events(void);

// Focus
void input_set_focus(DFNode* node);
DFNode* input_get_focus(void);
void input_release_focus(void);

#endif // DECKFLOW2D_INPUT_H
