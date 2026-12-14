#include <dougui.h>
#include <raylib.h>
#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };

static Rectangle to_raylib(dui::Rect r) { return Rectangle{ r.x, r.y, r.width, r.height }; }
static Color to_raylib(dui::Color c) { return Color{ c.r, c.g, c.b, c.a }; }

static float raylib_roundness(Rectangle r, float radius) {
    float shortest_side = std::min(r.width, r.height);
    if (shortest_side <= 0.0f) return 0.0f;
    return std::clamp(2.0f * radius / shortest_side, 0.0f, 1.0f);
}

static dui::Color shade(dui::Color c, float amount) {
    auto channel = [amount](uint8_t v) {
        float shaded = amount > 0.0f ? v + (255.0f - v) * amount : v * (1.0f + amount);
        return static_cast<uint8_t>(std::clamp(shaded, 0.0f, 255.0f));
    };
    return dui::Color{ channel(c.r), channel(c.g), channel(c.b), c.a };
}

constexpr float UI_SCALE = 1.5f;

constexpr float px(float value) { return value * UI_SCALE; }

static dui::Spacing spacing(float left, float top, float right, float bottom) {
    return dui::Spacing{ px(left), px(top), px(right), px(bottom) };
}

constexpr int ROUNDED_RECT_SEGMENTS = 8;
constexpr const char* RESOURCES_DIR = DOUGUI_EXAMPLE_RESOURCES;
constexpr uint64_t INTER_FONT = 1;
constexpr int INTER_FONT_BASE_SIZE = 64;
constexpr uint64_t DOUG_TEXTURE = 1;
constexpr uint64_t UI_FRAME_TEXTURE = 2;
constexpr float UI_FRAME_INSET = 32.0f;
constexpr float FRAME_CONTENT_PADDING = UI_FRAME_INSET + px(8.0f);
constexpr float DOUG_CARD_WIDTH = px(500.0f);
constexpr float STASH_CARD_WIDTH = px(360.0f);
constexpr float BAR_WIDTH = px(220.0f);
constexpr float BAR_HEIGHT = px(14.0f);
constexpr int STAT_COUNT = 3;
constexpr int VIBES_STAT = 2;
constexpr size_t MAX_SNACKS = 8;

constexpr dui::Color TEXT_DARK = dui::Color::from(0x2D3142FF);
constexpr dui::Color TEXT_MUTED = dui::Color::from(0x7A7F8CFF);
constexpr dui::Color CARD_BORDER = dui::Color::from(0xD9DCE3FF);
constexpr dui::Color BAR_TRACK = dui::Color::from(0xEEF0F4FF);
constexpr dui::Color SOFT_BACKGROUND = dui::Color::from(0xF4F5F8FF);
constexpr dui::Color DISABLED_BUTTON = dui::Color::from(0xE4E6EBFF);
constexpr dui::Color ADD_BUTTON = dui::Color::from(0x27AE60FF);
constexpr dui::Color CLEAR_BUTTON = dui::Color::from(0x828797FF);
constexpr dui::Color DIALOG_NAME = dui::Color::from(0xF2C94CFF);
constexpr dui::Color DIALOG_TEXT = dui::Color::from(0xF4F5F8FF);
constexpr dui::Color FRAME_TEXT_MUTED = dui::Color::from(0xB8BCD8FF);

struct Stat {
    const char* name;
    float value;
    dui::Color color;
};

struct Action {
    const char* label;
    const char* message;
    float deltas[STAT_COUNT];
    dui::Color color;
};

struct SnackKind {
    const char* name;
    dui::Color color;
};

struct Snack {
    int id;
    int kind;
};

const Action ACTIONS[] = {
    { "Wave", "Doug waves back enthusiastically!", { 0.15f, -0.05f, 0.05f }, dui::Color::from(0xEB5757FF) },
    { "Sit", "Doug sits. It is a very good sit.", { -0.05f, 0.15f, 0.0f }, dui::Color::from(0x2F80EDFF) },
    { "Nap", "Doug takes a nap. Vibes restored.", { -0.1f, 0.05f, 0.2f }, dui::Color::from(0x9B51E0FF) },
};

const SnackKind SNACK_KINDS[] = {
    { "Banana", dui::Color::from(0xF2C94CFF) },
    { "Chocolate chip cookie", dui::Color::from(0xA0522DFF) },
    { "Slice of pizza", dui::Color::from(0xEB5757FF) },
    { "Pretzel", dui::Color::from(0xC08A4BFF) },
    { "Grapes", dui::Color::from(0x9B51E0FF) },
    { "Blueberry muffin", dui::Color::from(0x2F80EDFF) },
    { "Pickle", dui::Color::from(0x6FCF97FF) },
};
constexpr int SNACK_KIND_COUNT = sizeof(SNACK_KINDS) / sizeof(SNACK_KINDS[0]);

struct DougState {
    Stat stats[STAT_COUNT] = {
        { "Waving", 0.4f, dui::Color::from(0xF2994AFF) },
        { "Sitting", 0.7f, dui::Color::from(0x56CCF2FF) },
        { "Vibes", 0.55f, dui::Color::from(0x6FCF97FF) },
    };
    int actions_taken = 0;
    std::string message = "Doug is waiting for you to do something.";
    std::vector<Snack> snacks = { { 0, 0 }, { 1, 1 }, { 2, 2 } };
    int next_snack_id = 3;
};

static void apply_action(DougState& state, const Action& action) {
    for (int i = 0; i < STAT_COUNT; i++) {
        state.stats[i].value = std::clamp(state.stats[i].value + action.deltas[i], 0.0f, 1.0f);
    }
    state.actions_taken++;
    state.message = action.message;
}

static void add_snack(DougState& state) {
    if (state.snacks.size() >= MAX_SNACKS) return;
    Snack snack{ state.next_snack_id, state.next_snack_id % SNACK_KIND_COUNT };
    state.next_snack_id++;
    state.snacks.push_back(snack);
    state.message = std::string(SNACK_KINDS[snack.kind].name) + " added to the stash.";
}

static void eat_snack(DougState& state, int snack_id) {
    auto it = std::find_if(state.snacks.begin(), state.snacks.end(), [snack_id](const Snack& s) { return s.id == snack_id; });
    if (it == state.snacks.end()) return;
    state.message = std::string("Doug ate the ") + SNACK_KINDS[it->kind].name + ". Delicious!";
    state.stats[VIBES_STAT].value = std::min(state.stats[VIBES_STAT].value + 0.1f, 1.0f);
    state.snacks.erase(it);
}

static dui::TextStyle text_style(float size, dui::Color color) {
    return dui::TextStyle{
        .text_config = {
            .font = INTER_FONT,
            .font_size = px(size),
            .text_color = color,
            .font_spacing = 0.0f,
        },
    };
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1920, 1080, "DougUI Basic Raylib Example");
    SetTargetFPS(60);

    Font default_font = GetFontDefault();
    Font inter_font = LoadFontEx((std::string(RESOURCES_DIR) + "/Inter.ttf").c_str(), INTER_FONT_BASE_SIZE, nullptr, 0);
    GenTextureMipmaps(&inter_font.texture);
    SetTextureFilter(inter_font.texture, TEXTURE_FILTER_TRILINEAR);
    std::unordered_map<uint64_t, Font> fonts = { { INTER_FONT, inter_font } };
    auto font_for = [&](uint64_t handle) {
        auto it = fonts.find(handle);
        return it != fonts.end() ? it->second : default_font;
    };

    Texture2D doug_texture = LoadTexture((std::string(RESOURCES_DIR) + "/Doug_sit_and_wave.png").c_str());
    Texture2D ui_frame_texture = LoadTexture((std::string(RESOURCES_DIR) + "/ui_3x3.png").c_str());
    std::unordered_map<uint64_t, Texture2D> textures = {
        { DOUG_TEXTURE, doug_texture },
        { UI_FRAME_TEXTURE, ui_frame_texture },
    };
    dui::Texture ui_frame{
        .handle = UI_FRAME_TEXTURE,
        .size = { static_cast<float>(ui_frame_texture.width), static_cast<float>(ui_frame_texture.height) },
        .insets = { UI_FRAME_INSET, UI_FRAME_INSET, UI_FRAME_INSET, UI_FRAME_INSET },
    };
    float doug_height = px(96.0f);
    float doug_width = doug_texture.height > 0 ? doug_height * doug_texture.width / doug_texture.height : doug_height;

    dui::UIContext ui;
    ui.set_measure_text_function([&](std::string_view text, const dui::TextConfig& config) {
        Vector2 size = MeasureTextEx(font_for(config.font), std::string(text).c_str(), config.font_size, config.font_spacing);
        return dui::Vec2(size.x, size.y);
    });

    DougState state;

    auto button = [&](const std::string& key, const std::string& label, dui::Color color, bool enabled,
                      float text_size, dui::Spacing padding, std::function<void()> on_click) {
        dui::PanelStyle style{
            .padding = padding,
            .align_y = dui::AlignY::center,
            .corner_roundness = dui::uniform_roundness(px(dui::rounded_lg)),
            .background_color = enabled ? color : DISABLED_BUTTON,
        };
        auto label_text = [&] { ui.text(label, text_style(text_size, enabled ? dui::white : TEXT_MUTED)); };

        if (!enabled) {
            ui.panel(style, label_text);
            return;
        }

        ui.panel(style, dui::Callbacks{
            .label = key.c_str(),
            .on_hover = [color](dui::Element& element) { element.style.background_color = shade(color, 0.2f); },
            .on_active = [color](dui::Element& element) { element.style.background_color = shade(color, -0.2f); },
            .on_click = [on_click](dui::Element&) { on_click(); },
        }, label_text);
    };

    auto doug_card = [&] {
        ui.panel({
            .sizing = { dui::fixed(DOUG_CARD_WIDTH), dui::fit() },
            .padding = dui::padding(px(24)),
            .flex_dir = dui::FlexDir::column,
            .child_gap = px(20),
            .corner_roundness = dui::uniform_roundness(px(dui::rounded_2xl)),
            .background_color = dui::white,
            .border_width = px(2),
            .border_color = CARD_BORDER,
        }, [&] {
            ui.panel({
                .sizing = { dui::grow(), dui::fit() },
                .flex_dir = dui::FlexDir::row,
                .child_gap = px(16),
                .background_color = dui::transparent,
            }, [&] {
                ui.panel({
                    .sizing = { dui::fixed(doug_width), dui::fixed(doug_height) },
                    .background_color = dui::white,
                    .texture = { .handle = DOUG_TEXTURE, .size = { doug_width, doug_height } },
                });

                ui.panel({
                    .flex_dir = dui::FlexDir::column,
                    .align_y = dui::AlignY::center,
                    .child_gap = px(6),
                    .background_color = dui::transparent,
                }, [&] {
                    ui.text("Doug", text_style(40, TEXT_DARK));
                    ui.text("Level " + std::to_string(1 + state.actions_taken / 3) + " Professional Sitter", text_style(18, TEXT_MUTED));
                });
            });

            ui.panel({
                .sizing = { dui::grow(), dui::fit() },
                .flex_dir = dui::FlexDir::column,
                .child_gap = px(12),
                .background_color = dui::transparent,
            }, [&] {
                for (const Stat& stat : state.stats) {
                    ui.panel({
                        .sizing = { dui::grow(), dui::fit() },
                        .flex_dir = dui::FlexDir::row,
                        .child_gap = px(12),
                        .background_color = dui::transparent,
                    }, [&] {
                        ui.text(stat.name, text_style(20, TEXT_DARK));

                        ui.panel({
                            .sizing = { dui::fixed(BAR_WIDTH), dui::fixed(BAR_HEIGHT) },
                            .align_y = dui::AlignY::center,
                            .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                            .background_color = BAR_TRACK,
                        }, [&] {
                            ui.panel({
                                .sizing = { dui::fixed(BAR_WIDTH * stat.value), dui::fixed(BAR_HEIGHT) },
                                .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                                .background_color = stat.color,
                            });
                        });

                        ui.text(std::to_string(static_cast<int>(stat.value * 100.0f + 0.5f)) + "%", text_style(20, TEXT_MUTED));
                    });
                }
            });

            ui.panel({
                .flex_dir = dui::FlexDir::row,
                .child_gap = px(12),
                .background_color = dui::transparent,
            }, [&] {
                for (const Action& action : ACTIONS) {
                    const Action* current = &action;
                    button(action.label, action.label, action.color, true, 20, spacing(20, 10, 20, 10),
                           [current, &state] { apply_action(state, *current); });
                }
            });
        });
    };

    auto dialog_box = [&] {
        ui.panel({
            .sizing = { dui::grow(), dui::fit() },
            .padding = dui::padding(FRAME_CONTENT_PADDING),
            .flex_dir = dui::FlexDir::column,
            .child_gap = px(8),
            .background_color = dui::white,
            .texture = ui_frame,
        }, [&] {
            ui.text("Doug", text_style(20, DIALOG_NAME));
            ui.text(state.message, text_style(22, DIALOG_TEXT));
        });
    };

    auto stash_card = [&] {
        ui.panel({
            .sizing = { dui::fixed(STASH_CARD_WIDTH), dui::fit() },
            .padding = dui::padding(FRAME_CONTENT_PADDING),
            .flex_dir = dui::FlexDir::column,
            .child_gap = px(16),
            .background_color = dui::white,
            .texture = ui_frame,
        }, [&] {
            ui.panel({
                .sizing = { dui::grow(), dui::fit() },
                .flex_dir = dui::FlexDir::column,
                .child_gap = px(4),
                .background_color = dui::transparent,
            }, [&] {
                ui.text("Snack Stash", text_style(28, DIALOG_TEXT));
                ui.text(std::to_string(state.snacks.size()) + " of " + std::to_string(MAX_SNACKS) + " snacks", text_style(16, FRAME_TEXT_MUTED));
            });

            ui.panel({
                .sizing = { dui::grow(), dui::fit() },
                .flex_dir = dui::FlexDir::column,
                .child_gap = px(8),
                .background_color = dui::transparent,
            }, [&] {
                if (state.snacks.empty()) {
                    ui.panel({
                        .sizing = { dui::grow(), dui::fit() },
                        .padding = spacing(14, 12, 14, 12),
                        .corner_roundness = dui::uniform_roundness(px(dui::rounded_md)),
                        .background_color = SOFT_BACKGROUND,
                    }, [&] {
                        ui.text("The stash is empty. Doug is sad.", text_style(16, TEXT_MUTED));
                    });
                    return;
                }

                for (const Snack& snack : state.snacks) {
                    const SnackKind& kind = SNACK_KINDS[snack.kind];
                    int snack_id = snack.id;

                    ui.panel({
                        .sizing = { dui::grow(), dui::fit() },
                        .padding = spacing(12, 8, 8, 8),
                        .corner_roundness = dui::uniform_roundness(px(dui::rounded_md)),
                        .background_color = SOFT_BACKGROUND,
                    }, [&] {
                        ui.panel({
                            .sizing = { dui::grow(), dui::fit() },
                            .flex_dir = dui::FlexDir::row,
                            .child_gap = px(10),
                            .background_color = dui::transparent,
                        }, [&] {
                            ui.panel({
                                .sizing = { dui::fixed(px(12)), dui::fixed(px(12)) },
                                .align_y = dui::AlignY::center,
                                .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                                .background_color = kind.color,
                            });

                            ui.text(kind.name, dui::TextStyle{
                                .text_config = text_style(17, TEXT_DARK).text_config,
                                .align_y = dui::AlignY::center,
                            });

                            button("eat_" + std::to_string(snack_id), "Eat", kind.color, true, 15, spacing(12, 5, 12, 5),
                                   [snack_id, &state] { eat_snack(state, snack_id); });
                        });
                    });
                }
            });

            ui.panel({
                .flex_dir = dui::FlexDir::row,
                .child_gap = px(12),
                .background_color = dui::transparent,
            }, [&] {
                bool can_add = state.snacks.size() < MAX_SNACKS;
                bool can_clear = !state.snacks.empty();
                button("add_snack", can_add ? "Add snack" : "Stash is full", ADD_BUTTON, can_add, 18, spacing(16, 8, 16, 8),
                       [&state] { add_snack(state); });
                button("clear_snacks", "Clear", CLEAR_BUTTON, can_clear, 18, spacing(16, 8, 16, 8),
                       [&state] {
                           state.snacks.clear();
                           state.message = "Doug stares at the empty stash.";
                       });
            });
        });
    };

    while (!WindowShouldClose()) {
        dui::MouseState mouse_state{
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

        ui.begin_ui({ GetScreenWidth(), GetScreenHeight() }, mouse_state, dui::FlexDir::column);

        ui.panel({
            .flex_dir = dui::FlexDir::column,
            .align_x = dui::AlignX::center,
            .align_y = dui::AlignY::center,
            .child_gap = px(24),
            .background_color = dui::transparent,
        }, [&] {
            ui.panel({
                .flex_dir = dui::FlexDir::row,
                .child_gap = px(24),
                .background_color = dui::transparent,
            }, [&] {
                doug_card();
                stash_card();
            });

            dialog_box();
        });

        ui.end_ui();

        BeginDrawing();
        ClearBackground(Color{ 38, 41, 54, 255 });

        for (const dui::RenderCommand& render_command : ui.render()) {
            std::visit(overloaded{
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
                    auto it = textures.find(cmd.texture_handle);
                    if (it == textures.end()) {
                        DrawRectangleRec(to_raylib(cmd.bounds), PURPLE);
                        return;
                    }

                    const Texture2D& texture = it->second;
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
                    DrawTextEx(font_for(cmd.font_handle), std::string(cmd.text).c_str(), Vector2{ cmd.top_left.x, cmd.top_left.y }, cmd.size, cmd.spacing, to_raylib(cmd.color));
                },
                [](const auto&) {},
            }, render_command);
        }

        EndDrawing();
    }

    UnloadFont(inter_font);
    UnloadTexture(ui_frame_texture);
    UnloadTexture(doug_texture);
    CloseWindow();

    return 0;
}
