#include <dougui_raylib.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

static dui::Color shade(dui::Color c, float amount) {
    auto channel = [amount](uint8_t v) {
        float shaded = amount > 0.0f ? v + (255.0f - v) * amount : v * (1.0f + amount);
        return static_cast<uint8_t>(std::clamp(shaded, 0.0f, 255.0f));
    };
    return dui::Color{ channel(c.r), channel(c.g), channel(c.b), c.a };
}

constexpr float UI_SCALE = 1.5f;

static constexpr float px(float value) { return value * UI_SCALE; }

static dui::Spacing spacing(float left, float top, float right, float bottom) {
    return dui::Spacing{ px(left), px(top), px(right), px(bottom) };
}

constexpr const char* RESOURCES_DIR = DOUGUI_EXAMPLE_RESOURCES;
constexpr int INTER_FONT_BASE_SIZE = 64;
constexpr float UI_FRAME_INSET = 32.0f;
constexpr float FRAME_CONTENT_PADDING = UI_FRAME_INSET + px(8.0f);
constexpr float DOUG_CARD_WIDTH = px(500.0f);
constexpr float STASH_CARD_WIDTH = px(360.0f);
constexpr float BAR_WIDTH = px(220.0f);
constexpr float BAR_HEIGHT = px(14.0f);
constexpr float PERCENT_WIDTH = px(52.0f);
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

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1920, 1080, "DougUI Basic Raylib Example");
    SetTargetFPS(60);

    raylib_resource_registry.init();

    Font inter_font = LoadFontEx((std::string(RESOURCES_DIR) + "/Inter.ttf").c_str(), INTER_FONT_BASE_SIZE, nullptr, 0);
    GenTextureMipmaps(&inter_font.texture);
    SetTextureFilter(inter_font.texture, TEXTURE_FILTER_TRILINEAR);
    auto inter_font_handle = raylib_resource_registry.register_font(inter_font);
    auto text_style = [inter_font_handle](float size, dui::Color color) {
        return dui::TextStyle{
            .text_config = {
                .font = inter_font_handle,
                .font_size = px(size),
                .text_color = color,
                .font_spacing = 0.0f,
            },
        };
    };

    Texture2D doug_texture = LoadTexture((std::string(RESOURCES_DIR) + "/Doug_sit_and_wave.png").c_str());
    Texture2D ui_frame_texture = LoadTexture((std::string(RESOURCES_DIR) + "/ui_3x3.png").c_str());
    auto ui_frame_texture_handle = raylib_resource_registry.register_texture(ui_frame_texture);
    auto doug_texture_handle = raylib_resource_registry.register_texture(doug_texture);
    dui::Texture ui_frame{
        .handle = ui_frame_texture_handle,
        .size = { static_cast<float>(ui_frame_texture.width), static_cast<float>(ui_frame_texture.height) },
        .insets = { UI_FRAME_INSET, UI_FRAME_INSET, UI_FRAME_INSET, UI_FRAME_INSET },
    };
    float doug_height = px(96.0f);
    float doug_width = doug_texture.height > 0 ? doug_height * doug_texture.width / doug_texture.height : doug_height;

    dui::UIContext ui;
    ui.set_measure_text_function(example_measure_text_function);

    DougState state;

    auto button = [&](const std::string& key, const std::string& label, dui::Color color, bool enabled,
                      float text_size, dui::Spacing padding, std::function<void()> on_click) {
        dui::PanelStyle style{
            .padding = padding,
            .child_align_y = dui::AlignY::center,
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
                .child_align_y = dui::AlignY::center,
                .child_gap = px(16),
                .background_color = dui::transparent,
            }, [&] {
                ui.panel({
                    .sizing = { dui::fixed(doug_width), dui::fixed(doug_height) },
                    .background_color = dui::white,
                    .texture = { .handle = doug_texture_handle, .size = { doug_width, doug_height } },
                });

                ui.panel({
                    .flex_dir = dui::FlexDir::column,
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
                        .child_align_y = dui::AlignY::center,
                        .child_gap = px(12),
                        .background_color = dui::transparent,
                    }, [&] {
                        ui.panel({
                            .sizing = { dui::grow(), dui::fit() },
                            .background_color = dui::transparent,
                        }, [&] {
                            ui.text(stat.name, text_style(20, TEXT_DARK));
                        });

                        ui.panel({
                            .sizing = { dui::fixed(BAR_WIDTH), dui::fixed(BAR_HEIGHT) },
                            .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                            .background_color = BAR_TRACK,
                        }, [&] {
                            ui.panel({
                                .sizing = { dui::fixed(BAR_WIDTH * stat.value), dui::fixed(BAR_HEIGHT) },
                                .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                                .background_color = stat.color,
                            });
                        });

                        ui.panel({
                            .sizing = { dui::fixed(PERCENT_WIDTH), dui::fit() },
                            .child_align_x = dui::AlignX::right,
                            .background_color = dui::transparent,
                        }, [&] {
                            ui.text(std::to_string(static_cast<int>(stat.value * 100.0f + 0.5f)) + "%", text_style(20, TEXT_MUTED));
                        });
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
                            .child_align_y = dui::AlignY::center,
                            .child_gap = px(10),
                            .background_color = dui::transparent,
                        }, [&] {
                            ui.panel({
                                .sizing = { dui::fixed(px(12)), dui::fixed(px(12)) },
                                .corner_roundness = dui::uniform_roundness(dui::rounded_full),
                                .background_color = kind.color,
                            });

                            ui.panel({
                                .sizing = { dui::grow(), dui::fit() },
                                .background_color = dui::transparent,
                            }, [&] {
                                ui.text(kind.name, text_style(17, TEXT_DARK));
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
        ui.begin_ui({ GetScreenWidth(), GetScreenHeight() }, get_raylib_mouse_state(), dui::FlexDir::column);

        ui.panel({
            .sizing = { dui::grow(), dui::grow() },
            .child_align_x = dui::AlignX::center,
            .child_align_y = dui::AlignY::center,
            .background_color = dui::transparent,
        }, [&] {
            ui.panel({
                .flex_dir = dui::FlexDir::column,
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
        });

        ui.end_ui();

        BeginDrawing(); {
            ClearBackground(Color{ 38, 41, 54, 255 });

            example_render_ui(ui);
        } EndDrawing();
    }

    raylib_resource_registry.unload_all();
    CloseWindow();

    return 0;
}
