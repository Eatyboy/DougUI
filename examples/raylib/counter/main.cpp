#include <raylib.h>
#include <dougui.h>
#include <dougui_raylib.h>

#include <format>

constexpr const char* RESOURCES_DIR = DOUGUI_EXAMPLE_RESOURCES;
constexpr int INTER_FONT_BASE_SIZE = 64;

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(800, 600, "DougUI Raylib Counter Example");
    SetTargetFPS(60);

    raylib_resource_registry.init();

    Font inter_font = LoadFontEx((std::string(RESOURCES_DIR) + "/Inter.ttf").c_str(), INTER_FONT_BASE_SIZE, nullptr, 0);
    GenTextureMipmaps(&inter_font.texture);
    SetTextureFilter(inter_font.texture, TEXTURE_FILTER_TRILINEAR);
    auto inter_font_handle = raylib_resource_registry.register_font(inter_font);


    dui::UIContext ui;
    ui.set_measure_text_function(example_measure_text_function);

    auto button = [&](const std::string& label, dui::Color color, bool enabled, float text_size, dui::Spacing padding, std::function<void()> on_click) {
        dui::PanelStyle style{
            .padding = padding,
            .child_align_y = dui::AlignY::center,
            .corner_roundness = dui::uniform_roundness(dui::rounded_lg),
            .background_color = color,
        };
        auto label_text = [&]{ 
            ui.text(label, {
                .text_config = {
                    .font = inter_font_handle,
                    .font_size = text_size,
                }
            });
        };

        if (!enabled) {
            ui.panel(style, label_text);
            return;
        }

        ui.panel(style, dui::Callbacks{
            .label = label.c_str(),
            .on_hover = [color](dui::Element& element) { element.style.background_color = dui::lighten(element.style.background_color, 0.2f); },
            .on_active = [color](dui::Element& element) { element.style.background_color = dui::darken(element.style.background_color, 0.2f); },
            .on_click = [on_click](dui::Element&) { on_click(); },
        }, label_text);
    };

    int count = 0;

    while (!WindowShouldClose()) {
        ui.begin_ui({ GetScreenWidth(), GetScreenHeight() }, get_raylib_mouse_state(), dui::FlexDir::column); {
            using namespace dui;
            ui.panel(dui::PanelStyle{
                .positioning = anchored(AlignX::center, AlignY::center),
                .flex_dir = FlexDir::column,
                .child_align_x = AlignX::center,
                .child_gap = 100.0f,
                .background_color = dui::BLANK,
            }, [&] {
                ui.text("Counter", {
                    .text_config = {
                        .font = inter_font_handle,
                        .font_size = 56,
                    }
                });
                ui.text(std::format("{}", count), {
                    .text_config = {
                        .font = inter_font_handle,
                        .font_size = 72,
                    }
                });
                ui.panel(dui::PanelStyle{
                    .flex_dir = dui::FlexDir::row,
                    .child_gap = 8.0f,
                    .background_color = dui::BLANK,
                }, [&] {
                    button("+ 1", dui::gray, true, 24, dui::padding(8.0f), [&count] { count++; });
                    button("- 1", dui::gray, true, 24, dui::padding(8.0f), [&count] { count--; });
                    button("reset", dui::gray, true, 24, dui::padding(8.0f), [&count] { count = 0; });
                });
            });
        } ui.end_ui();

        BeginDrawing(); {
            ClearBackground(RAYWHITE);
            example_render_ui(ui);
        } EndDrawing();
    }

    raylib_resource_registry.unload_all();
    CloseWindow();

    return 0;
}
