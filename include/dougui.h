#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <new>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include <variant>
#include <string_view>
#include <span>
#include <array>

namespace dui {

constexpr float EPSILON = 0.000001f;
constexpr float DEFAULT_FONT_SIZE = 24;

constexpr int CORNER_COUNT = 4;
constexpr int TOP_LEFT_CORNER = 0;
constexpr int TOP_RIGHT_CORNER = 1;
constexpr int BOTTOM_LEFT_CORNER = 2;
constexpr int BOTTOM_RIGHT_CORNER = 3;

inline bool approximately(float a, float b) {
    return std::fabs(a - b) < EPSILON;
}

constexpr float lerp(float a, float b, float t) { return a + t * (b - a); }

struct Vec2;

struct Int2 {
    int x = 0;
    int y = 0;

    Int2() = default;
    Int2(int x, int y) : x(x), y(y) {}
    Int2(float x, float y) : x(static_cast<int>(x)), y(static_cast<int>(y)) {}
    Int2(Vec2 v);

    struct Hash {
        // ChatGPT ass hash function
        size_t operator()(const Int2& v) const {
            std::size_t h1 = std::hash<int>()(v.x);
            std::size_t h2 = std::hash<int>()(v.y);
            return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
        }
    };

    Int2 operator+(const Int2& other) const {
        return Int2(x + other.x, y + other.y);
    }

    Int2 operator-(const Int2& other) const {
        return Int2(x - other.x, y - other.y);
    }

    Int2 operator*(const Int2& other) const {
        return Int2(x * other.x, y * other.y);
    }

    Int2 operator/(const Int2& other) const {
        return Int2(x / other.x, y / other.y);
    }

    Int2 operator*(int scalar) const {
        return Int2(x * scalar, y * scalar);
    }

    Int2 operator/(int scalar) const {
        return Int2(x / scalar, y / scalar);
    }

    friend Int2 operator*(int scalar, const Int2& i) {
        return Int2(i.x * scalar, i.y * scalar);
    }

    Int2 operator-() const {
        return Int2(-x, -y);
    }

    Int2 operator%(const Int2& other) const {
        return Int2(x % other.x, y % other.y);
    }

    Int2& operator+=(const Int2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Int2& operator-=(const Int2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Int2& operator*=(const Int2& other) {
        x *= other.x;
        y *= other.y;
        return *this;
    }

    Int2& operator/=(const Int2& other) {
        x /= other.x;
        y /= other.y;
        return *this;
    }

    Int2& operator*=(int scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    Int2& operator/=(int scalar) {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    bool operator==(const Int2& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Int2& other) const {
        return x != other.x || y != other.y;
    }

    static int dot(Int2 a, Int2 b) {
        return a.x * b.x + a.y * b.y;
    }

    static int distance_sq(Int2 a, Int2 b) {
        return (b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y);
    }

    static float distance(Int2 a, Int2 b) {
        return std::sqrt(static_cast<float>(distance_sq(a, b)));
    }

    float magnitude() const {
        return std::sqrt(static_cast<float>(this->magnitude_sq()));
    }

    int magnitude_sq() const {
        return x * x + y * y;
    }

    static const Int2 zero;
    static const Int2 one;
    static const Int2 up;
    static const Int2 down;
    static const Int2 left;
    static const Int2 right;
    static const Int2 min;
    static const Int2 max;
};

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float f) : x(f), y(f) {}
    constexpr Vec2(float x, float y) : x(x), y(y) {}
    Vec2(int x, int y) : x(static_cast<float>(x)), y(static_cast<float>(y)) {}
    Vec2(Int2 i) : x(static_cast<float>(i.x)), y(static_cast<float>(i.y)) {}

    struct Hash {
        size_t operator()(const Vec2& v) const {
            return std::hash<float>()(v.x) ^ (std::hash<float>()(v.y) << 1);
        }
    };

    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }

    Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }

    Vec2 operator*(const Vec2& other) const {
        return Vec2(x * other.x, y * other.y);
    }

    Vec2 operator/(const Vec2& other) const {
        return Vec2(x / other.x, y / other.y);
    }

    Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }

    Vec2 operator/(float scalar) const {
        return Vec2(x / scalar, y / scalar);
    }

    friend Vec2 operator*(float scalar, const Vec2& i) {
        return Vec2(i.x * scalar, i.y * scalar);
    }

    Vec2 operator-() const {
        return Vec2(-x, -y);
    }

    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vec2& operator-=(const Vec2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vec2& operator*=(const Vec2& other) {
        x *= other.x;
        y *= other.y;
        return *this;
    }

    Vec2& operator/=(const Vec2& other) {
        x /= other.x;
        y /= other.y;
        return *this;
    }

    Vec2& operator*=(int scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    Vec2& operator/=(int scalar) {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    bool operator==(const Vec2& other) const {
        return approximately(x, other.x) && approximately(y, other.y);
    }

    bool operator!=(const Vec2& other) const {
        return !approximately(x, other.x) || !approximately(y, other.y);
    }

    static float dot(Vec2 a, Vec2 b) {
        return a.x * b.x + a.y * b.y;
    }

    static float distance_sq(Vec2 a, Vec2 b) {
        return (b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y);
    }

    static float distance(Vec2 a, Vec2 b) {
        return std::sqrt(distance_sq(a, b));
    }

    float magnitude() const {
        return std::sqrt(this->magnitude_sq());
    }

    float magnitude_sq() const {
        return x * x + y * y;
    }

    Vec2 abs() const {
        return Vec2{ fabs(x), fabs(y) };
    }

    static Vec2 component_max(Vec2 a, Vec2 b) {
        return Vec2(fmaxf(a.x, b.x), fmaxf(a.y, b.y));
    }

    static Vec2 component_min(Vec2 a, Vec2 b) {
        return Vec2(fminf(a.x, b.x), fminf(a.y, b.y));
    }

    static const Vec2 zero;
    static const Vec2 one;
    static const Vec2 up;
    static const Vec2 down;
    static const Vec2 left;
    static const Vec2 right;
    static const Vec2 min;
    static const Vec2 max;
};

inline Int2::Int2(Vec2 v) : x(static_cast<int>(v.x)), y(static_cast<int>(v.y)) {}

inline const Int2 Int2::zero(0, 0);
inline const Int2 Int2::one(1, 1);
inline const Int2 Int2::up(0, -1);
inline const Int2 Int2::down(0, 1);
inline const Int2 Int2::left(-1, 0);
inline const Int2 Int2::right(1, 0);
inline const Int2 Int2::min(std::numeric_limits<int>::min(), std::numeric_limits<int>::min());
inline const Int2 Int2::max(std::numeric_limits<int>::max(), std::numeric_limits<int>::max());

inline const Vec2 Vec2::zero(0, 0);
inline const Vec2 Vec2::one(1, 1);
inline const Vec2 Vec2::up(0, -1);
inline const Vec2 Vec2::down(0, 1);
inline const Vec2 Vec2::left(-1, 0);
inline const Vec2 Vec2::right(1, 0);
inline const Vec2 Vec2::min(-std::numeric_limits<float>::max(), -std::numeric_limits<float>::max());
inline const Vec2 Vec2::max(std::numeric_limits<float>::max(), std::numeric_limits<float>::max());

constexpr Vec2 lerp(Vec2 a, Vec2 b, float t) { 
    return {
        lerp(a.x, b.x, t),
        lerp(a.y, b.y, t)
    };
}

struct Rect {
    float x;
    float y;
    float width;
    float height;

    Rect() = default;
    Rect(float x, float y, float width, float height): x(x), y(y), width(width), height(height) {}
    Rect(Vec2 pos, Vec2 size) : x(pos.x), y(pos.y), width(size.x), height(size.y) {}

    std::array<Vec2, 2> to_bounds() const {
        return { Vec2{ x, y }, Vec2{ x + width, y + height } };
    }
};

struct Color {
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    uint8_t a = 255;

    static constexpr Color from(uint32_t rgba) {
        return {
            .r = uint8_t(rgba >> 24),
            .g = uint8_t(rgba >> 16),
            .b = uint8_t(rgba >> 8),
            .a = uint8_t(rgba),
        };
    }
};

constexpr Color lerp(Color a, Color b, float t) { 
    return Color{
        static_cast<uint8_t>(lerp(static_cast<float>(a.r), static_cast<float>(b.r), t)),
        static_cast<uint8_t>(lerp(static_cast<float>(a.g), static_cast<float>(b.g), t)),
        static_cast<uint8_t>(lerp(static_cast<float>(a.b), static_cast<float>(b.b), t)),
        static_cast<uint8_t>(lerp(static_cast<float>(a.a), static_cast<float>(b.a), t)),
    };
}

constexpr Color transparent = {0,0,0,0};
constexpr Color white = { 255,255,255 };
constexpr Color black = {0,0,0};
constexpr Color gray = {130,130,130};
constexpr Color light_gray = {200,200,200};
constexpr Color dark_gray = {80,80,80};

constexpr Color darken(Color c, float amount) { return lerp(c, black, amount); }
constexpr Color lighten(Color c, float amount) { return lerp(c, white, amount); }

struct NineSliceInsets {
    float left = 0;
    float right = 0;
    float top = 0;
    float bottom = 0;
};

struct Texture {
    uint64_t handle = 0;
    Vec2 size;
    NineSliceInsets insets;
};

struct Arena {
    std::byte* buffer = nullptr;
    size_t capacity = 0;
    size_t offset = 0;

    Arena(size_t new_capacity) {
        buffer = static_cast<std::byte*>(::operator new(new_capacity));
        capacity = new_capacity;
        offset = 0;
    }

    ~Arena() { if (buffer) ::operator delete(buffer); }

    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;

    void clear() noexcept { offset = 0; }

    template<typename T, typename... Args>
    T* alloc(Args&&... args) {
        size_t align = alignof(T);
        size_t aligned_offset = (offset + (align - 1)) & ~(align - 1);

        if (aligned_offset + sizeof(T) > capacity) {
            return nullptr;
        }

        void* ptr = static_cast<void*>(buffer + aligned_offset);

        T* obj = nullptr;
        try {
            obj = new (ptr) T(std::forward<Args>(args)...);
        } catch (...) {
            throw;
        }

        offset = aligned_offset + sizeof(T);
        return obj;
    }
};

inline bool point_in_rect(Vec2 point, Vec2 rect_pos, Vec2 rect_size, std::array<float, CORNER_COUNT> radii) {
    Vec2 half_size = 0.5f * rect_size;
    Vec2 center = rect_pos + half_size;
    Vec2 local_point = point - center;
    float radius = (local_point.x < 0)
        ? (local_point.y < 0)
            ? radii[TOP_LEFT_CORNER]
            : radii[BOTTOM_LEFT_CORNER]
        : (local_point.y < 0)
            ? radii[TOP_RIGHT_CORNER]
            : radii[BOTTOM_RIGHT_CORNER];
    Vec2 q = (point - center).abs() - half_size + Vec2(radius);
    float d = (Vec2::component_max(q, Vec2::zero)).magnitude() + fminf(fmaxf(q.x, q.y), 0.0f) - radius;
    return d < 0.0f;
}

inline float smoothstep(float value) {
    return 3.0f * value * value - 2.0f * value * value * value;
}

struct InputButtonState {
    bool down = false;
    bool pressed = false;
    bool released = false;
};

struct MouseState {
    Vec2 mouse_pos = { 0, 0 };
    InputButtonState left;
    InputButtonState right;
    InputButtonState middle;
};

enum class AlignX {
    left,
    center,
    right,
};

enum class AlignY {
    top,
    center,
    bottom,
};

constexpr float to_fraction(AlignX a) { return a == AlignX::left ? 0.0f : a == AlignX::center ? 0.5f : 1.0f; }
constexpr float to_fraction(AlignY a) { return a == AlignY::top ? 0.0f : a == AlignY::center ? 0.5f : 1.0f; }

enum class PositionMode {
    relative,
    absolute,
    floating,
};

struct Positioning {
    PositionMode mode = PositionMode::relative;
    Vec2 offset = { 0, 0 };
    Vec2 anchor = { 0, 0 };
    Vec2 pivot = { 0, 0 };
};

inline Positioning absolute(Vec2 offset) { return Positioning{ PositionMode::absolute, offset }; }
inline Positioning anchored(Vec2 anchor, Vec2 offset = {}) { return { PositionMode::absolute, offset, anchor, anchor }; }
inline Positioning anchored(Vec2 anchor, Vec2 pivot, Vec2 offset) { return { PositionMode::absolute, offset, anchor, pivot }; }
inline Positioning anchored(AlignX x, AlignY y, Vec2 offset = {}) {
    Vec2 a = { to_fraction(x), to_fraction(y) };
    return { PositionMode::absolute, offset, a, a };
}

enum class FlexDir {
    row,
    column,
};

enum class SizingMode {
    fit,
    grow,
    percent,
    fixed,
};

struct Sizing {
    SizingMode mode = SizingMode::fit;
    float value = 0.0f;
};

struct Dim {
    Sizing width;
    Sizing height;
};

inline Sizing fit(float size) { return {SizingMode::fit, size}; }
inline Sizing grow(float size) { return {SizingMode::grow, size}; }
inline Sizing percent(float size) { return { SizingMode::percent, std::clamp(size, 0.0f, 1.0f) }; }
inline Sizing fixed(float size) { return { SizingMode::fixed, size }; }
inline Sizing fit() { return fit(0); }
inline Sizing grow() { return grow(0); }

struct Spacing {
    float left = 0.0f;
    float top = 0.0f;
    float right = 0.0f;
    float bottom = 0.0f;
};

inline Spacing margin(float margin) { return Spacing{ margin, margin, margin, margin }; }
inline Spacing padding(float padding) { return Spacing{ padding, padding, padding, padding }; }

inline std::array<float, CORNER_COUNT> uniform_roundness(float roundness) { return { roundness, roundness, roundness, roundness }; }

struct TextConfig {
    uint64_t font = 0;
    float font_size = DEFAULT_FONT_SIZE;
    Color text_color = black;
    float font_spacing = 2;
    bool is_wrap = false;
};

struct Style {
    Dim sizing = { fit(), fit() };
    Spacing padding;
    Spacing margin;

    Positioning positioning;
    FlexDir flex_dir = FlexDir::row;
    AlignX child_align_x = AlignX::left;
    AlignY child_align_y = AlignY::top;
    float child_gap = 0;

    std::array<float, CORNER_COUNT> corner_roundness = { 0 };
    Color background_color = gray;

    Texture texture;

    float border_width = 0;
    Color border_color = dark_gray;

    TextConfig text_config;
};

inline bool is_nine_sliced(const Style& style) {
    const NineSliceInsets& n = style.texture.insets;
    return n.left > 0 || n.right > 0 || n.top > 0 || n.bottom > 0;
}

constexpr float rounded_sm = 2.0f;
constexpr float rounded = 4.0f;
constexpr float rounded_md = 6.0f;
constexpr float rounded_lg = 8.0f;
constexpr float rounded_xl = 12.0f;
constexpr float rounded_2xl = 16.0f;
constexpr float rounded_3xl = 24.0f;
constexpr float rounded_full = -1.0f;

// I got this idea from Rad Debugger
enum class ElementFlags : uint64_t {
    none = 0,

    // Interaction
    mouse_clickable     = (1ll << 0),
    keyboard_clickable  = (1ll << 1),
    scrollable_x        = (1ll << 2),
    scrollable_y        = (1ll << 4),
    disabled            = (1ll << 5),

    // Layout
    floating_x          = (1ll << 10),
    floating_y          = (1ll << 11),
    allow_overflow_x    = (1ll << 12),
    allow_overflow_y    = (1ll << 13),
    clip                = (1ll << 14),

    // View
    draw_background     = (1ll << 20),
    draw_border         = (1ll << 21),
    draw_text           = (1ll << 22),
    draw_image          = (1ll << 23),
    draw_drop_shadow    = (1ll << 24),
    draw_hot_effects    = (1ll << 25),
    draw_active_effects = (1ll << 26),

    // Composite
    clickable  = mouse_clickable | keyboard_clickable,
    floating   = floating_x | floating_y,
    scrollable = scrollable_x | scrollable_y,
};

constexpr ElementFlags operator|(ElementFlags a, ElementFlags b) { return ElementFlags(uint64_t(a) | uint64_t(b)); }
constexpr ElementFlags operator&(ElementFlags a, ElementFlags b) { return ElementFlags(uint64_t(a) & uint64_t(b)); }
constexpr ElementFlags operator~(ElementFlags a) { return ElementFlags(~uint64_t(a)); }
constexpr ElementFlags operator|=(ElementFlags& a, ElementFlags b) { return a = a | b; }
constexpr ElementFlags operator&=(ElementFlags& a, ElementFlags b) { return a = a & b; }
constexpr bool has(ElementFlags flag_set, ElementFlags flag) { return uint64_t(flag_set) & uint64_t(flag); }

struct Element {
    Element* parent = nullptr;
    std::vector<Element*> children;

    Vec2 position = Vec2::zero;
    Vec2 size = Vec2::zero;
    Style style;
    std::string label;
    uint64_t id = 0;

    std::function<void(Element&)> on_hover = nullptr;
    std::function<void(Element&)> on_active = nullptr;
    std::function<void(Element&)> on_click = nullptr;

    inline float width() const { return size.x; }
    inline float height() const { return size.y; }

    inline Rect get_rect() const {
        return Rect{
            position.x,
            position.y,
            size.x,
            size.y
        };
    }

    inline bool is_text() const {
        return style.text_config.font != 0;
    }

    inline int in_flow_child_count() const {
        int result = 0;
        for (auto* child : children) {
            if (child->style.positioning.mode == PositionMode::relative) {
                result++;
            }
        }
        return result;
    }
};

struct Callbacks {
    const char* label = nullptr;
    std::function<void(Element&)> on_hover = nullptr;
    std::function<void(Element&)> on_active = nullptr;
    std::function<void(Element&)> on_click = nullptr;
};

struct PanelStyle {
    Dim sizing = { fit(), fit() };
    Spacing padding;
    Spacing margin;

    Positioning positioning;
    FlexDir flex_dir = FlexDir::row;
    AlignX child_align_x = AlignX::left;
    AlignY child_align_y = AlignY::top;
    float child_gap = 0;

    std::array<float, CORNER_COUNT> corner_roundness = { 0 };
    Color background_color = white;

    Texture texture;

    float border_width = 0;
    Color border_color = dark_gray;

    bool is_active = true;

    inline Style to_style() const {
        return Style{
            .sizing = sizing,
            .padding = padding,
            .margin = margin,
            .positioning = positioning,
            .flex_dir = flex_dir,
            .child_align_x = child_align_x,
            .child_align_y = child_align_y,
            .child_gap = child_gap,
            .corner_roundness = corner_roundness,
            .background_color = background_color,
            .texture = texture,
            .border_width = border_width,
            .border_color = border_color,
        };
    }
};

struct TextStyle {
    TextConfig text_config;

    Positioning positioning;
    Spacing margin;

    bool is_active = true;

    inline Style to_style() const {
        return Style{
            .sizing = { fit(), fixed(0) },
            .margin = margin,
            .positioning = positioning,
            .text_config = text_config
        };
    }
};

struct RectRenderCommand {
    Rect bounds;
    Color fill_color;
    Color border_color;
    float border_width = 0;
    float corner_radii[CORNER_COUNT] = { 0 };
    float edge_softness = 1;
};

struct ImageRenderCommand {
    Rect bounds;
    uint64_t texture_handle = 0;
    Color tint = white;
    float corner_radii[CORNER_COUNT] = { 0 };
    NineSliceInsets nine_slice_insets;
};

struct TextRenderCommand {
    Vec2 top_left;
    std::string_view text;
    uint64_t font_handle = 0;
    float size = DEFAULT_FONT_SIZE;
    float spacing = 2.0f;
    Color color = black;
};

struct ClipRenderCommand {
    Rect rect;
};

struct CustomRenderCommand {
    Rect bounds;
    void* user_data;
};

using RenderCommand = std::variant<
    RectRenderCommand,
    ImageRenderCommand,
    TextRenderCommand,
    ClipRenderCommand,
    CustomRenderCommand
>;

enum class Rect2DRenderSampleMode : uint32_t {
    solid = 0, // Ignore the texture (useful for rects that are a single solid color)
    rgba = 1, // For textured rects or rects with a gradient
    alpha = 2, // Treat red as the alpha channel (useful for text rendering)
};

struct Rect2DRenderInstance {
    Vec2 xy0, xy1; // Screen rect corners in normalized device coordinates (0.0 to 1.0)
    Vec2 uv0, uv1; // Source uvs
    Color colors[CORNER_COUNT]; // Colors per corner (top-left, top-right, bottom-left, bottom-right)
    float corner_radii[CORNER_COUNT]; // Corner radius per corner (top-left, top-right, bottom-left, bottom-right)
    float border_width = 0; // Border thickness in pixels
    float edge_softness = 1; // Anti-aliasing width in pixels
    Rect2DRenderSampleMode sample_mode = Rect2DRenderSampleMode::solid;
    float _pad = 0; // For 16-byte alignment
};

/// <summary>
/// Helper for std::visit, particularly when visiting render commands
/// </summary>
template<class... Ts> 
struct overloaded : Ts... { 
    using Ts::operator()...; 
};

inline uint64_t get_element_id(const char* label, Element* parent) {
    uint64_t hash = 1469598103934665603ull;
    while (*label) {
        hash ^= (unsigned char)(*label++);
        hash *= 1099511628211ull;
    }
    return hash ^ parent->id;
}

inline void add_callbacks(Element* element, Callbacks callbacks) {
    if (element == nullptr) return;
    if (callbacks.label == nullptr) return;

    element->id = get_element_id(callbacks.label, element->parent);
    element->on_hover = callbacks.on_hover;
    element->on_active = callbacks.on_active;
    element->on_click = callbacks.on_click;
}

class UIContext {
public:
    Vec2 screen_size = Vec2::zero;
    Element* root = nullptr;
    uint64_t hot_id = 0;
    uint64_t active_id = 0;

    UIContext(size_t arena_size = sizeof(Element) * 256) : element_arena(arena_size) {}

    void begin_ui(Vec2 current_screen_size, MouseState current_frame_mouse_state, FlexDir root_flex_dir = FlexDir::row);
    void end_ui();

    std::span<RenderCommand> render();

    void panel(const PanelStyle& style);
    void panel(const PanelStyle& style, const std::function<void()> children);
    void panel(const PanelStyle& style, Callbacks callbacks);
    void panel(const PanelStyle& style, Callbacks callbacks, const std::function<void()> children);
    void text(std::string text, const TextStyle& style);

    using MeasureTextFunction = std::function<Vec2(std::string_view, const TextConfig&)>;
    void set_measure_text_function(MeasureTextFunction measure_text_function) {
        this->measure_text_function = std::move(measure_text_function);
    }
private:
    Arena element_arena;
    MouseState mouse_state;
    bool is_context_active = false;
    std::vector<uint64_t> id_stack;
    std::vector<Element*> element_stack;
    MeasureTextFunction measure_text_function;

    std::vector<RenderCommand> render_command_buffer;
    size_t render_command_count = 0;

    void open_element(const Style& style = {});
    void close_element();

    void fit_heights(Element* element);
    void wrap_text();
    void grow_widths();
    void grow_heights();
    void layout_elements();
    void resolve_callbacks();

    void render(Element* element);
};

inline void UIContext::begin_ui(Vec2 current_screen_size, MouseState current_frame_mouse_state, FlexDir root_flex_dir) {
    element_arena.clear();
    element_stack.clear();

    screen_size = current_screen_size;
    mouse_state = current_frame_mouse_state;

    is_context_active = true;

    open_element(Style{.sizing = {dui::fixed(screen_size.x), dui::fixed(screen_size.y)}, .flex_dir = root_flex_dir, .background_color = transparent});
    root = element_stack.back();
}

inline void UIContext::end_ui() {
    close_element();
    is_context_active = false;

    grow_widths();
    wrap_text();
    fit_heights(root);
    grow_heights();
    layout_elements();
    resolve_callbacks();
}

inline void UIContext::open_element(const Style& style) {
    if (!is_context_active) return;

    Element* element = element_arena.alloc<Element>();
    if (element == nullptr) return;

    if (!element_stack.empty()) {
        element->parent = element_stack.back();
        element_stack.back()->children.push_back(element);
    }

    element->style = style;
    if (style.sizing.width.mode == SizingMode::fixed) element->size.x = style.sizing.width.value;
    if (style.sizing.height.mode == SizingMode::fixed) element->size.y = style.sizing.height.value;

    element_stack.push_back(element);
}

inline void UIContext::close_element() {
    if (!is_context_active) return;

    Element* element = element_stack.back();
    element_stack.pop_back();
    Element* parent = element->parent;

    if (parent == nullptr) return;

    if (element->is_text()) {
        element->size = measure_text_function(element->label, element->style.text_config);
    }

    float total_child_gap = fmaxf(static_cast<float>(element->in_flow_child_count()) - 1, 0) * element->style.child_gap;

    Texture image = element->style.texture;
    if (element->style.sizing.width.mode == SizingMode::fit) {
        if (element->style.texture.handle != 0 && !is_nine_sliced(element->style)) {
            element->size.x = image.size.x;
        } else {
            element->size.x += element->style.padding.left + element->style.padding.right;
            if (element->style.flex_dir == FlexDir::row) element->size.x += total_child_gap;
            if (is_nine_sliced(element->style)) {
                const NineSliceInsets& n = element->style.texture.insets;
                element->size.x = fmaxf(element->size.x, n.left + n.right);
            }
        }
    }

    if (parent->style.sizing.width.mode == SizingMode::fit && element->style.positioning.mode == PositionMode::relative) {
        float effective_width = element->size.x + element->style.margin.left + element->style.margin.right;
        parent->size.x = parent->style.flex_dir == FlexDir::row
            ? parent->size.x + effective_width
            : fmaxf(effective_width, parent->size.x);
    }
}

inline void UIContext::fit_heights(Element* element) {
    if (element == nullptr) return;
    Element* parent = element->parent;

    for (auto* child : element->children) fit_heights(child);

    float total_child_gap = fmaxf(static_cast<float>(element->in_flow_child_count()) - 1, 0) * element->style.child_gap;

    if (element->style.sizing.height.mode == SizingMode::fit) {
        Texture image = element->style.texture;
        if (image.handle != 0 && !is_nine_sliced(element->style)) {
            element->size.y = image.size.y;
        } else {
            element->size.y += element->style.padding.top + element->style.padding.bottom;
            if (element->style.flex_dir == FlexDir::column) element->size.y += total_child_gap;
            if (is_nine_sliced(element->style)) {
                const NineSliceInsets& n = element->style.texture.insets;
                element->size.y = fmaxf(element->size.y, n.top + n.bottom);
            }
        }
    }

    if (parent == nullptr) return;

    if (parent->style.sizing.height.mode == SizingMode::fit && element->style.positioning.mode == PositionMode::relative) {
        float effective_height = element->size.y + element->style.margin.top + element->style.margin.bottom;
        parent->size.y = parent->style.flex_dir == FlexDir::row
            ? fmaxf(effective_height, parent->size.y) 
            : parent->size.y + effective_height;
    }
}

inline void UIContext::wrap_text() {
    element_stack.clear();
    element_stack.push_back(root);
    while (!element_stack.empty()) {
        Element* element = element_stack.back();
        element_stack.pop_back();
        for (Element* child : element->children) element_stack.push_back(child);

        if (!element->is_text() || !element->style.text_config.is_wrap) continue;
    }
}

inline void UIContext::grow_widths() {
    element_stack.clear();
    element_stack.push_back(root);
    while (!element_stack.empty()) {
        Element* element = element_stack.back();
        element_stack.pop_back();
        for (Element* child : element->children) element_stack.push_back(child);

        bool is_flex_row = element->style.flex_dir == FlexDir::row;

        float remaining_width = element->width();
        remaining_width -= element->style.padding.left + element->style.padding.right;

        std::vector<Element*> width_growable_children;
        for (Element* child : element->children) {
            if (child->style.positioning.mode == PositionMode::floating) {
                if (child->style.sizing.width.mode == SizingMode::grow) {
                    child->size.x = root->width() - child->style.margin.left - child->style.margin.right;
                }
                continue;
            } else if (child->style.positioning.mode == PositionMode::absolute) {
                if (child->style.sizing.width.mode == SizingMode::grow) {
                    child->size.x = element->width() - child->style.margin.left - child->style.margin.right;
                }
                continue;
            }

            if (is_flex_row) remaining_width -= child->width() + child->style.margin.left + child->style.margin.right;
            if (child->style.sizing.width.mode == SizingMode::grow) width_growable_children.push_back(child);
        }

        if (width_growable_children.empty()) continue;

        if (!is_flex_row) {
            for (auto* child : width_growable_children) {
                child->size.x = remaining_width - child->style.margin.left - child->style.margin.right;
            }
            continue;
        }
        
        remaining_width -= fmaxf(static_cast<float>(element->in_flow_child_count()) - 1, 0) * element->style.child_gap;

        while (remaining_width > EPSILON) {
            float smallest_width = width_growable_children.front()->width();
            float second_smallest_width = std::numeric_limits<float>::max();
            float width_to_add = remaining_width;
            for (auto* child : width_growable_children) {
                if (child->width() < smallest_width) {
                    second_smallest_width = smallest_width;
                    smallest_width = child->width();
                }
                if (child->width() > smallest_width) {
                    second_smallest_width = fminf(second_smallest_width, child->width());
                    width_to_add = second_smallest_width - smallest_width;
                }
            }

            width_to_add = fminf(width_to_add, remaining_width / width_growable_children.size());

            for (auto* child : width_growable_children) {
                if (approximately(child->width(), smallest_width)) {
                    child->size.x += width_to_add;
                    remaining_width -= width_to_add;
                }
            }
        }
    }
}

inline void UIContext::grow_heights() {
    element_stack.clear();
    element_stack.push_back(root);
    while (!element_stack.empty()) {
        Element* element = element_stack.back();
        element_stack.pop_back();
        for (Element* child : element->children) element_stack.push_back(child);

        bool is_flex_column = element->style.flex_dir == FlexDir::column;

        float remaining_height = element->height();
        remaining_height -= element->style.padding.top + element->style.padding.bottom;

        std::vector<Element*> height_growable_children;
        for (Element* child : element->children) {
            if (child->style.positioning.mode == PositionMode::floating) {
                if (child->style.sizing.height.mode == SizingMode::grow) {
                    child->size.y = root->height() - child->style.margin.top - child->style.margin.bottom;
                }
                continue;
            }
            if (child->style.positioning.mode == PositionMode::absolute) {
                if (child->style.sizing.height.mode == SizingMode::grow) {
                    child->size.y = element->height() - child->style.margin.top - child->style.margin.bottom;
                }
                continue;
            }

            if (is_flex_column) remaining_height -= child->height() + child->style.margin.top + child->style.margin.bottom;
            if (child->style.sizing.height.mode == SizingMode::grow) height_growable_children.push_back(child);
        }

        if (height_growable_children.empty()) continue;

        if (!is_flex_column) {
            for (auto* child : height_growable_children) {
                child->size.y = remaining_height - child->style.margin.top - child->style.margin.bottom;
            }
            continue;
        }

        remaining_height -= fmaxf(static_cast<float>(element->in_flow_child_count()) - 1, 0) * element->style.child_gap;

        while (remaining_height > EPSILON) {
            float smallest_height = height_growable_children.front()->height();
            float second_smallest_height = std::numeric_limits<float>::max();
            float height_to_add = remaining_height;
            for (auto* child : height_growable_children) {
                if (child->height() < smallest_height) {
                    second_smallest_height = smallest_height;
                    smallest_height = child->height();
                }
                if (child->height() > smallest_height) {
                    second_smallest_height = fminf(second_smallest_height, child->height());
                    height_to_add = second_smallest_height - smallest_height;
                }
            }

            height_to_add = fminf(height_to_add, remaining_height / height_growable_children.size());

            for (auto* child : height_growable_children) {
                if (approximately(child->height(), smallest_height)) {
                    child->size.y += height_to_add;
                    remaining_height -= height_to_add;
                }
            }
        }
    }
}

inline void UIContext::layout_elements() {
    element_stack.clear();
    element_stack.push_back(root);
    while (!element_stack.empty()) {
        Element* element = element_stack.back();
        element_stack.pop_back();

        if (element->children.empty()) continue;
        for (Element* child : element->children) element_stack.push_back(child);

        bool is_flex_row = element->style.flex_dir == FlexDir::row;

        float total_along_space = is_flex_row 
            ? element->size.x - element->style.padding.left - element->style.padding.right
            : element->size.y - element->style.padding.top - element->style.padding.bottom;
        float total_along_child_size = 0.0f;
        for (Element* child : element->children) {
            if (child->style.positioning.mode != PositionMode::relative) continue;
            total_along_child_size += is_flex_row 
                ? child->size.x + child->style.margin.left + child->style.margin.right
                : child->size.y + child->style.margin.top + child->style.margin.bottom;
        }
        float total_child_gap = fmaxf(static_cast<float>(element->in_flow_child_count()) - 1, 0) * element->style.child_gap;
        float along_free_space = total_along_space - total_along_child_size - total_child_gap;

        float cursor = is_flex_row
            ? element->style.padding.left + to_fraction(element->style.child_align_x) * along_free_space
            : element->style.padding.top + to_fraction(element->style.child_align_y) * along_free_space;

        for (Element* child : element->children) {
            if (child->style.positioning.mode == PositionMode::floating) {
                child->position = root->position + child->style.positioning.anchor * root->size - child->style.positioning.pivot * child->size + child->style.positioning.offset;
            } else if (child->style.positioning.mode == PositionMode::absolute) {
                child->position = element->position + child->style.positioning.anchor * element->size - child->style.positioning.pivot * child->size + child->style.positioning.offset;
            } else {
                child->position = element->position + child->style.positioning.offset;

                if (is_flex_row) {
                    float across_free_space = element->size.y - element->style.padding.top - element->style.padding.bottom
                        - child->size.y - child->style.margin.top - child->style.margin.bottom;
                    child->position.x += cursor + child->style.margin.left;
                    child->position.y += element->style.padding.top + child->style.margin.top + to_fraction(element->style.child_align_y) * across_free_space;
                    cursor += child->size.x + child->style.margin.left + child->style.margin.right + element->style.child_gap;
                } else {
                    float across_free_space = element->size.x - element->style.padding.left - element->style.padding.right
                        - child->size.x - child->style.margin.left - child->style.margin.right;
                    child->position.x += element->style.padding.left + child->style.margin.left + to_fraction(element->style.child_align_x) * across_free_space;
                    child->position.y += cursor + child->style.margin.top;
                    cursor += child->size.y + child->style.margin.top + child->style.margin.bottom + element->style.child_gap;
                }
            }
        }
    }
}

inline void UIContext::resolve_callbacks() {
    element_stack.clear();
    element_stack.push_back(root);
    while (!element_stack.empty()) {
        Element* curr = element_stack.back();
        element_stack.pop_back();
        for (Element* child : curr->children) element_stack.push_back(child);

        if (curr->id == 0) continue;

        if (point_in_rect(mouse_state.mouse_pos, curr->position, curr->size, curr->style.corner_roundness)) {
            hot_id = curr->id;
            if (curr->on_hover != nullptr) curr->on_hover(*curr);
            if (mouse_state.left.down) {
                active_id = curr->id;
                if (curr->on_active != nullptr) curr->on_active(*curr);
            }
            if (curr->on_click != nullptr && mouse_state.left.released && active_id == curr->id) {
                curr->on_click(*curr);
            }
        }
    }
    if (mouse_state.left.released) active_id = 0;
}

inline void UIContext::render(Element* element) {
    if (element == nullptr) return;

    const Style& style = element->style;

    if (element->is_text()) {
        render_command_buffer.emplace_back(TextRenderCommand{
            .top_left = element->position,
            .text = element->label,
            .font_handle = style.text_config.font,
            .size = style.text_config.font_size,
            .spacing = style.text_config.font_spacing,
            .color = style.text_config.text_color,
        });
        render_command_count++;
    }
    else {
        Texture image = element->style.texture;
        if (image.handle != 0) {
            auto render_command = ImageRenderCommand{
                .bounds = element->get_rect(),
                .texture_handle = style.texture.handle,
                .tint = style.background_color,
                .nine_slice_insets = style.texture.insets,
            };
            for (int i = 0; i < CORNER_COUNT; i++) {
                float corner_roundness = style.corner_roundness[i] == dui::rounded_full
                    ? 0.5f * fminf(element->size.x, element->size.y)
                    : style.corner_roundness[i];
                render_command.corner_radii[i] = corner_roundness;
            }
            render_command_buffer.push_back(render_command);
            render_command_count++;
        } else {
            auto render_command = RectRenderCommand{
                .bounds = element->get_rect(),
                .fill_color = style.background_color,
                .border_color = style.border_color,
                .border_width = style.border_width,
                .edge_softness = 1,
            };
            for (int i = 0; i < CORNER_COUNT; i++) {
                float corner_roundness = style.corner_roundness[i] == dui::rounded_full
                    ? 0.5f * fminf(element->size.x, element->size.y)
                    : style.corner_roundness[i];
                render_command.corner_radii[i] = corner_roundness;
            }
            render_command_buffer.push_back(render_command);
            render_command_count++;
        }
    }

    for (Element* element : element->children) {
        render(element);
    }
}

inline std::span<RenderCommand> UIContext::render() {
    render_command_buffer.clear();
    render_command_count = 0;

    render(root);

    return std::span<RenderCommand>{render_command_buffer}.first(render_command_count);
}

inline void UIContext::panel(const PanelStyle& style) {
    open_element(style.to_style());
    close_element();
}

inline void UIContext::panel(const PanelStyle& style, const std::function<void()> children) {

    open_element(style.to_style());
    children();
    close_element();
}

inline void UIContext::panel(const PanelStyle& style, Callbacks callbacks) {
    open_element(style.to_style());
    dui::add_callbacks(element_stack.back(), callbacks);
    close_element();
}

inline void UIContext::panel(const PanelStyle& style, Callbacks callbacks, const std::function<void()> children) {
    open_element(style.to_style());
    dui::add_callbacks(element_stack.back(), callbacks);
    children();
    close_element();
}

inline void UIContext::text(std::string text, const TextStyle& style) {
    open_element(style.to_style());
    Element* element = element_stack.back();
    element->label = text;
    close_element();
}

}
