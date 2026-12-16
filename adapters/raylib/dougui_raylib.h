#pragma once

#include <dougui.h>
#include <raylib.h>

#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <string_view>
#include <string>
#include <variant>
#include <algorithm>

constexpr uint64_t DEFAULT_FONT_HANDLE = 0;
constexpr uint64_t MISSING_TEXTURE_HANDLE = 0;
constexpr int ROUNDED_RECT_SEGMENTS = 8;

/// <summary>
/// A registry for Raylib textures and fonts that provides resource handles for DougUI elements. 
/// Make sure to call <c>raylib_resource_registry.init()</c> after <c>InitWindow()</c> and 
/// <c>raylib_resource_registry.unload_all()</c> before <c>CloseWindow()</c>.
/// </summary>
class RaylibResourceRegistry {
public:
    /// <summary>
    /// Initialize the registry. Call after <c>InitWindow()</c>
    /// </summary>
    void init() {
        auto default_font = GetFontDefault();
        font_registry[DEFAULT_FONT_HANDLE] = default_font;

        Image missing_image = GenImageChecked(16, 16, 4, 4, MAGENTA, BLACK);
        Texture2D missing_texture = LoadTextureFromImage(missing_image);
        UnloadImage(missing_image);
        SetTextureFilter(missing_texture, TEXTURE_FILTER_POINT);
        texture_registry[MISSING_TEXTURE_HANDLE] = missing_texture;
    }

    /// <summary>
    /// Register a Raylib texture
    /// </summary>
    /// <param name="texture">The Raylib texture to register</param>
    /// <returns>A handle to the texture</returns>
    uint64_t register_texture(Texture2D texture) {
        uint64_t handle = texture_accumulator++;
        texture_registry[handle] = texture;
        return handle;
    }

    /// <summary>
    /// Register a Raylib font
    /// </summary>
    /// <param name="font">The Raylib font to register</param>
    /// <returns>A handle to the font</returns>
    uint64_t register_font(Font font) {
        uint64_t handle = font_accumulator++;
        font_registry[handle] = font;
        return handle;
    }

    /// <summary>
    /// Gets a registered texture from its handle.
    /// </summary>
    /// <param name="handle">The handle to the texture</param>
    /// <returns>The registered texture, or the purple and black missing texture if the handle was not for a registered texture</returns>
    Texture2D& get_texture(uint64_t handle) {
        auto it = texture_registry.find(handle);
        if (it == texture_registry.end()) {
            if (warned_texture_handles.insert(handle).second) {
                TraceLog(LOG_WARNING, "DOUGUI: Unknown/invalid texture handle: %llu", handle);
            }
            return texture_registry[MISSING_TEXTURE_HANDLE];
        }

        return it->second;
    }

    /// <summary>
    /// Gets a registered font from its handle.
    /// </summary>
    /// <param name="handle">The handle to the font</param>
    /// <returns>The registered font, or Raylib's default font if the handle was not for a registered font</returns>
    Font& get_font(uint64_t handle) {
        auto it = font_registry.find(handle);
        if (it == font_registry.end()) {
            if (warned_font_handles.insert(handle).second) {
                TraceLog(LOG_WARNING, "DOUGUI: Unknown/invalid font handle: %llu", handle);
            }
            return font_registry[DEFAULT_FONT_HANDLE];
        }

        return it->second;
    }

    /// <summary>
    /// Unload all registered fonts and textures. Call before <c>CloseWindow()</c>.
    /// </summary>
    void unload_all() {
        for (const auto& [handle, texture] : texture_registry) {
            UnloadTexture(texture);
        }
        for (const auto& [handle, font] : font_registry) {
            if (handle == DEFAULT_FONT_HANDLE) continue;
            UnloadFont(font);
        }
    }

private:
    std::unordered_map<uint64_t, Texture2D> texture_registry;
    std::unordered_map<uint64_t, Font> font_registry;
    std::unordered_set<uint64_t> warned_texture_handles;
    std::unordered_set<uint64_t> warned_font_handles;
    uint64_t texture_accumulator = 1;
    uint64_t font_accumulator = 1;
};

inline RaylibResourceRegistry raylib_resource_registry;

/// <summary>
/// Converts a DougUI rectangle to a Raylib rectangle
/// </summary>
static inline Rectangle to_raylib(dui::Rect r) { return Rectangle{ r.x, r.y, r.width, r.height }; }
/// <summary>
/// Converts a DougUI color to a Raylib rectangle
/// </summary>
static inline Color to_raylib(dui::Color c) { return Color{ c.r, c.g, c.b, c.a }; }

/// <summary>
/// Converts a DougUI pixel-based rounded rectangle to Raylib's proportional roundness
/// <param name="rect">The source rectangle</param>
/// <param name="radius">The pixel radius of rect</param>
/// <returns>The Raylib roundness (0.0f to 1.0f) for the rectangle</returns>
/// </summary>
static inline float raylib_roundness(Rectangle rect, float radius) {
    float shortest_side = std::min(rect.width, rect.height);
    if (shortest_side <= 0.0f) return 0.0f;
    return std::clamp(2.0f * radius / shortest_side, 0.0f, 1.0f);
}

/// <summary>
/// Gets the mouse state for the UI context from Raylib's mouse polling functions
/// </summary>
inline dui::MouseState get_raylib_mouse_state() {
    return {
        .mouse_pos = { GetMouseX(), GetMouseY() },
        .left = {
            .down = IsMouseButtonDown(MOUSE_BUTTON_LEFT),
            .pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
            .released = IsMouseButtonReleased(MOUSE_BUTTON_LEFT),
        },
        .right = {
            .down = IsMouseButtonDown(MOUSE_BUTTON_RIGHT),
            .pressed = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT),
            .released = IsMouseButtonReleased(MOUSE_BUTTON_RIGHT),
        },
        .middle = {
            .down = IsMouseButtonDown(MOUSE_BUTTON_MIDDLE),
            .pressed = IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE),
            .released = IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE),
        },
    };
}

/// <summary>
/// An example text measuring function for a DougUI UI context
/// </summary>
inline dui::Vec2 example_measure_text_function(std::string_view text, const dui::TextConfig& config) {
    Vector2 size = MeasureTextEx(raylib_resource_registry.get_font(config.font), std::string(text).c_str(), config.font_size, config.font_spacing);
    return dui::Vec2(size.x, size.y);
}

/// <summary>
/// An example DougUI renderer using Raylib. Note that rounded rectangles use their top left corner's radius for all corners.
/// </summary>
inline void example_render_ui(dui::UIContext& ui) {
    for (const dui::RenderCommand& render_command : ui.render()) {
        std::visit(dui::overloaded{
            [](const dui::RectRenderCommand& cmd) {
                Rectangle rect = to_raylib(cmd.bounds);
                float radius = cmd.corner_radii[0];
                if (cmd.fill_color.a > 0) {
                    DrawRectangleRounded(rect, raylib_roundness(rect, radius), ROUNDED_RECT_SEGMENTS, to_raylib(cmd.fill_color));
                }
                if (cmd.border_width > 0 && cmd.border_color.a > 0) {
                    float width = cmd.border_width;
                    Rectangle inner = { rect.x + width, rect.y + width, rect.width - 2 * width, rect.height - 2 * width };
                    if (inner.width > 0 && inner.height > 0) {
                        float inner_radius = std::max(radius - width, 0.0f);
                        DrawRectangleRoundedLinesEx(inner, raylib_roundness(inner, inner_radius), ROUNDED_RECT_SEGMENTS, width, to_raylib(cmd.border_color));
                    }
                }
            },
            [&](const dui::ImageRenderCommand& cmd) {
                const Texture2D& texture = raylib_resource_registry.get_texture(cmd.texture_handle);
                Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
                auto& ns = cmd.nine_slice_insets;
                if (ns.left > 0 || ns.right > 0 || ns.top > 0 || ns.bottom > 0) {
                    auto info = NPatchInfo{ source, int(ns.left), int(ns.top), int(ns.right), int(ns.bottom), NPATCH_NINE_PATCH };
                    DrawTextureNPatch(texture, info, to_raylib(cmd.bounds), Vector2{ 0.0f, 0.0f }, 0.0f, to_raylib(cmd.tint));
                } else {
                    DrawTexturePro(texture, source, to_raylib(cmd.bounds), Vector2{ 0.0f, 0.0f }, 0.0f, to_raylib(cmd.tint));
                }
            },
            [&](const dui::TextRenderCommand& cmd) {
                const Font& font = raylib_resource_registry.get_font(cmd.font_handle);
                DrawTextEx(font, std::string(cmd.text).c_str(), Vector2{ cmd.top_left.x, cmd.top_left.y }, cmd.size, cmd.spacing, to_raylib(cmd.color));
            },
            [](const auto&) {},
        }, render_command);
    }
}
