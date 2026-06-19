/**
 * @file ui.h
 * @brief DECKFLOW2D UI System
 * 
 * Complete UI system for in-game interfaces.
 */

#ifndef DECKFLOW2D_UI_H
#define DECKFLOW2D_UI_H

#include "../core/types.h"
#include "../core/defs.h"
#include "../scene/node.h"

// ============================================
// ANCHOR
// ============================================
typedef enum {
    ANCHOR_BEGIN,
    ANCHOR_CENTER,
    ANCHOR_END,
} Anchor;

// ============================================
// SIZE FLAGS
// ============================================
typedef enum {
    SIZE_FILL = 1 << 0,
    SIZE_EXPAND = 1 << 1,
    SIZE_SHRINK_CENTER = 1 << 2,
    SIZE_SHRINK_END = 1 << 3,
} SizeFlags;

// ============================================
// CONTROL
// ============================================
typedef enum {
    CONTROL_NONE,
    CONTROL_PANEL,
    CONTROL_BUTTON,
    CONTROL_LABEL,
    CONTROL_TEXTURE_RECT,
    CONTROL_NINE_PATCH,
    CONTROL_LINE_EDIT,
    CONTROL_TEXTEdit,
    CONTROL_CHECK_BOX,
    CONTROL_SLIDER,
    CONTROL_PROGRESS_BAR,
    CONTROL_POPUP_MENU,
    CONTROL_POPUP_PANEL,
    CONTROL_TREE,
    CONTROL_ITEM_LIST,
    CONTROL_TAB_CONTAINER,
    CONTROL_CONTAINER,
    CONTROL_BOX_CONTAINER,
    CONTROL_GRID_CONTAINER,
    CONTROL_CENTER_CONTAINER,
    CONTROL_DRAG_CONTAINER,
    CONTROL_COUNT
} ControlType;

typedef enum {
    LAYOUT_MODE_CONTAINER,
    LAYOUT_MODE_CONTAINER_ANCHORS,
    LAYOUT_MODE_FIXED_SIZE,
} LayoutMode;

typedef enum {
    FOCUS_MODE_NONE,
    FOCUS_MODE_CLICK,
    FOCUS_MODE_ALL,
} FocusMode;

typedef struct DFControl {
    // Base
    DFNode base;
    ControlType control_type;
    
    // Layout
    Rect2 rect;
    Rect2 rect_min;
    Vector2 anchors[4];  // left, top, right, bottom (as ratio 0-1)
    Vector2 margins[4];   // left, top, right, bottom
    LayoutMode layout_mode;
    
    // Transform
    Vector2 position;
    Vector2 size;
    Vector2 global_position;
    Anchor anchor_horizontal;
    Anchor anchor_vertical;
    
    // Sizing
    Vector2 size_flags_h;
    Vector2 size_flags_v;
    Vector2 custom_minimum_size;
    float size_flags_stretch_ratio;
    
    // Style
    Color modulate;
    Color self_modulate;
    Color builtin_bg;
    float rotation;
    Vector2 scale;
    int z_index_relative;
    
    // State
    bool clip_children;
    bool ignore_mouse;
    bool focus_mode;
    bool mouse_filter_h;
    bool is_dragging;
    
    // Input
    bool mouse_in;
    bool mouse_pressed;
    
    // Parent container
    struct DFControl* parent_control;
    int sort_order;
    
    // Callbacks
    void (*on_resized)(struct DFControl*);
    void (*on_tree_entered)(struct DFControl*);
    void (*on_draw)(struct DFControl*);
    
} DFControl;

// Control functions
DFControl* control_create(const char* name);
void control_free(DFControl* ctrl);
void control_set_position(DFControl* ctrl, Vector2 pos);
void control_set_size(DFControl* ctrl, Vector2 size);
Vector2 control_get_size(DFControl* ctrl);
Vector2 control_get_global_position(DFControl* ctrl);
void control_set_anchors(DFControl* ctrl, Vector2 left, Vector2 top, Vector2 right, Vector2 bottom);
void control_set_margins(DFControl* ctrl, float left, float top, float right, float bottom);
void control_set_layout_mode(DFControl* ctrl, LayoutMode mode);
void control_set_mouse_filter(DFControl* ctrl, int filter);
void control_set_focus_mode(DFControl* ctrl, FocusMode mode);
void control_set_clip_children(DFControl* ctrl, bool clip);
void control_set_rotation(DFControl* ctrl, float rot);
void control_set_scale(DFControl* ctrl, Vector2 scale);

// Size
void control_set_custom_minimum_size(DFControl* ctrl, Vector2 size);
Vector2 control_get_minimum_size(DFControl* ctrl);

// Mouse
bool control_has_mouse_over(DFControl* ctrl);
bool control_is_mouse_pressed(DFControl* ctrl);
Vector2 control_get_local_mouse_position(DFControl* ctrl);
Vector2 control_get_global_mouse_position(DFControl* ctrl);

// ============================================
// BUTTON
// ============================================
typedef struct DFButton {
    DFControl base;
    
    const char* text;
    bool flat;
    bool toggle_mode;
    bool pressed;
    bool toggled;
    
    // Style
    struct {
        Color normal;
        Color hover;
        Color pressed_c;
        Color disabled;
    } colors;
    
    // Callbacks
    void (*on_pressed)(struct DFButton*);
    void (*on_toggled)(struct DFButton*, bool toggled);
    
} DFButton;

DFButton* button_create(const char* text);
void button_set_text(DFButton* btn, const char* text);
void button_set_flat(DFButton* btn, bool flat);
void button_set_toggle_mode(DFButton* btn, bool toggle);
void button_set_pressed(DFButton* btn, bool pressed);
bool button_is_pressed(DFButton* btn);
bool button_is_toggled(DFButton* btn);

// ============================================
// LABEL
// ============================================
typedef struct {
    const char* text;
    int halign;
    int valign;
    bool autowrap;
    float clip_end;
    int max_lines_visible;
    Color color;
} LabelSettings;

typedef struct DFLabel {
    DFControl base;
    LabelSettings settings;
} DFLabel;

DFLabel* label_create(const char* text);
void label_set_text(DFLabel* lbl, const char* text);
void label_set_align(DFLabel* lbl, int halign);
void label_set_valign(DFLabel* lbl, int valign);
void label_set_autowrap(DFLabel* lbl, bool wrap);
void label_set_color(DFLabel* lbl, Color color);
void label_set_text_direction(DFLabel* lbl, int dir);

// ============================================
// TEXT EDIT
// ============================================
typedef struct DFTextEdit {
    DFControl base;
    
    const char* text;
    const char* placeholder;
    int cursor_position;
    int selection_from, selection_to;
    bool readonly;
    bool secret;
    int max_length;
    
    // Style
    Color text_color;
    Color selection_color;
    Color cursor_color;
    Color placeholder_color;
    
    // Callbacks
    void (*on_text_changed)(struct DFTextEdit*, const char* text);
    void (*on_text_submitted)(struct DFTextEdit*, const char* text);
    
} DFTextEdit;

DFTextEdit* textedit_create(void);
void textedit_set_text(DFTextEdit* edit, const char* text);
void textedit_insert_text(DFTextEdit* edit, int at, const char* text);
void textedit_append_text(DFTextEdit* edit, const char* text);
const char* textedit_get_text(DFTextEdit* edit);
void textedit_set_editable(DFTextEdit* edit, bool editable);
void textedit_set_secret(DFTextEdit* edit, bool secret);
void textedit_set_max_length(DFTextEdit* edit, int max);

// ============================================
// CHECKBOX
// ============================================
typedef struct {
    DFControl base;
    bool pressed;
    bool toggled;
    const char* text;
    void (*on_toggled)(struct DFCenterContainer*, bool toggled);
} DFCheckBox;

DFCheckBox* checkbox_create(const char* text);
void checkbox_set_pressed(DFCheckBox* cb, bool pressed);
bool checkbox_is_pressed(DFCheckBox* cb);

// ============================================
// SLIDER
// ============================================
typedef struct {
    DFControl base;
    float min_value;
    float max_value;
    float step;
    float value;
    bool scrollable;
    int orientation;  // 0=horizontal, 1=vertical
    void (*on_value_changed)(struct DFSlider*, float value);
} DFSlider;

DFSlider* slider_create(float min, float max, float step);
void slider_set_value(DFSlider* slider, float value);
float slider_get_value(DFSlider* slider);
void slider_set_step(DFSlider* slider, float step);

// ============================================
// PANEL
// ============================================
typedef struct DFPanel {
    DFControl base;
    Color bg_color;
    int panel_style;
} DFPanel;

DFPanel* panel_create(void);
void panel_set_bg_color(DFPanel* panel, Color color);

// ============================================
// CONTAINERS
// ============================================
typedef struct DFContainer {
    DFControl base;
    bool theme_cache_usage;
} DFContainer;

typedef struct {
    DFContainer base;
    int alignment;
} DFCenterContainer;

DFCenterContainer* center_container_create(void);

typedef struct {
    DFContainer base;
    bool vertical;
    int separation;
    int alignment;
} DFBoxContainer;

DFBoxContainer* vbox_create(void);
DFBoxContainer* hbox_create(void);
void box_container_set_alignment(DFBoxContainer* box, int align);
void box_container_set_separation(DFBoxContainer* box, int sep);

// ============================================
// PROGRESS BAR
// ============================================
typedef struct {
    DFControl base;
    float min_value;
    float max_value;
    float value;
    float step;
    float fill_mode;  // Fill from left, right, top, bottom
    bool percentage;
    Color bar_color;
    Color bg_color;
} DFProgressBar;

DFProgressBar* progressbar_create(void);
void progressbar_set_value(DFProgressBar* bar, float value);
float progressbar_get_value(DFProgressBar* bar);
void progressbar_set_range(DFProgressBar* bar, float min, float max);

// ============================================
// DIALOGS
// ============================================
typedef struct {
    DFControl base;
    const char* title;
    const char* dialog_text;
    const char* ok_button_text;
    int window_flags;
    void (*on_confirmed)(struct DFDialog*);
    void (*on_canceled)(struct DFDialog*);
} DFDialog;

typedef struct {
    DFDialog base;
    const char** buttons;
    int button_count;
    void (*on_action)(struct DFConfirmationDialog*, int button_index);
} DFConfirmationDialog;

DFConfirmationDialog* confirm_dialog_create(const char* title, const char* text);

// ============================================
// THEME
// ============================================
typedef struct DFTheme {
    // Fonts
    DFFont* default_font;
    float default_font_size;
    
    // Colors
    Color colors[32];
    
    // Sizes
    float sizes[32];
    
    // Styles
    struct {
        void* normal;
        void* hover;
        void* pressed;
        void* disabled;
    } button_styles;
    
} DFTheme;

DFTheme* theme_create(void);
void theme_free(DFTheme* theme);
void theme_set_default_font(DFTheme* theme, DFFont* font, float size);
void theme_set_color(DFTheme* theme, int color_index, Color color);
void theme_set_font_size(DFTheme* theme, int size_index, float size);

#endif // DECKFLOW2D_UI_H
