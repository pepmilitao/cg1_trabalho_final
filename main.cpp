#include "scenes/biblioteca.hpp"
#include "scenes/dinner.hpp"
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#include <raylib.h>

#include "scene_utils/eye.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"
#include "scenes/biblioteca.hpp"
#include "scenes/pool.hpp"
#include "scenes/sphere.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    SetTraceLogLevel(TraceLogLevel::LOG_NONE);

    // Câmera
    cg::Eye camera;

    camera.eye = {350, 230, 460};
    camera.at = {350, 100, 350};
    camera.up = {0, 1, 0};

    // Cenário
    cg::World world;
    cg::Pool scene(world);

    // Buffers
    const std::size_t frame_size = static_cast<std::size_t>(camera.width_res) * camera.height_res;

    std::vector<cg::SurfaceProperties> frame(frame_size);
    std::vector<::Color> pixels(frame_size);

    auto toByte = [](double value) -> unsigned char {
        return static_cast<unsigned char>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
    };

    // Converte o frame para pixels RGBA
    auto updatePixels = [&]() {
        for (int i = 0; i < camera.height_res; ++i) {
            for (int j = 0; j < camera.width_res; ++j) {
                const std::size_t index = static_cast<std::size_t>(i) * camera.width_res + j;
                const auto& color = frame[index].k_dif;
                pixels[index] = {toByte(color.x), toByte(color.y), toByte(color.z), 255};
            }
        }
    };

    // Renderiza a cena
    auto render = [&]() {
        auto start = std::chrono::high_resolution_clock::now();
        camera.renderFrame(world, frame);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
        std::cout << "Render time: " << elapsed << " ms | "
                  << "FPS estimado: " << 1000.0 / elapsed << '\n';
        updatePixels();
    };

    render();

    // Janela
    constexpr int panel_width = 420;

    InitWindow(camera.width_res + panel_width, camera.height_res, "CG1");

    if (!IsWindowReady()) {
        return 1;
    }

    SetTargetFPS(60);

    Image image = {pixels.data(), camera.width_res, camera.height_res, 1,
                   PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};

    Texture2D texture = LoadTextureFromImage(image);

    // Estado da interface
    int projection_option = static_cast<int>(camera.projection);
    Vector2 scroll = {0, 0};
    Rectangle scroll_view;
    Rectangle scroll_content = {0, 0, 380, 700};

    bool realtime_render = false; // false: renderiza só ao soltar o mouse
    bool needs_render = false;
    
    while (!WindowShouldClose()) {
        // Picking: somente na região da imagem
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            if (mouse.x >= 0 && mouse.x < camera.width_res && mouse.y >= 0 &&
                mouse.y < camera.height_res) {

                int j = static_cast<int>(mouse.x);
                int i = static_cast<int>(mouse.y);

                auto selected = camera.pick(i, j, world);

                if (selected) {
                    std::cout << selected << "\n";
                }
            }
        }

        BeginDrawing();

        ClearBackground(GRAY);

        // Imagem renderizada
        DrawTexture(texture, 0, 0, WHITE);

        // Painel do raygui
        GuiScrollPanel({510, 10, 400, 490}, "Controles da camera", scroll_content, &scroll,
                       &scroll_view);

        BeginScissorMode(static_cast<int>(scroll_view.x), static_cast<int>(scroll_view.y),
                         static_cast<int>(scroll_view.width), static_cast<int>(scroll_view.height));

        bool camera_changed = false;

        auto panelY = [&](float y) { return scroll_view.y + y + scroll.y; };

        auto panelX = [&](float x) { return scroll_view.x + x; };

        // Modo de renderização
        GuiCheckBox({panelX(15), panelY(15), 20, 20}, "Renderizar em tempo real",
                    &realtime_render);
        
        // Tipo de projeção
        GuiLabel({panelX(15), panelY(45), 300, 20}, "Projecao");

        GuiToggleGroup({panelX(15), panelY(70), 350, 25}, "Perspectiva\nOrtografica\nObliqua",
                       &projection_option);

        static int previous_projection = projection_option;

        if (projection_option != previous_projection) {
            previous_projection = projection_option;
            camera.projection = static_cast<cg::ProjectionType>(projection_option);
            camera_changed = true;
        }

        // Função auxiliar para criar sliders
        auto slider = [&](const char* label, double& value, double min, double max, int y) {
            char value_text[32];
            std::snprintf(value_text, sizeof(value_text), "%.2f", value);

            float updated = static_cast<float>(value);

            GuiSliderBar({panelX(40), panelY(static_cast<float>(y)), 300, 20}, label, value_text,
                         &updated, static_cast<float>(min), static_cast<float>(max));

            if (std::abs(updated - value) > 0.001) {
                value = updated;
                camera_changed = true;
            }
        };

        // Posição da câmera
        GuiLabel({panelX(15), panelY(165), 310, 20}, "Posicao (eye)");

        slider("X", camera.eye.x, 0, 1000, 190);
        slider("Y", camera.eye.y, 0, 1000, 215);
        slider("Z", camera.eye.z, 0, 1000, 240);

        // Ponto observado
        GuiLabel({panelX(15), panelY(280), 310, 20}, "Ponto observado (at)");

        slider("X", camera.at.x, 0, 1000, 305);
        slider("Y", camera.at.y, 0, 1000, 330);
        slider("Z", camera.at.z, 0, 1000, 355);

        // Vetor vertical
        GuiLabel({panelX(15), panelY(385), 310, 20}, "Vetor vertical (up)");

        slider("X", camera.up.x, -2, 2, 410);
        slider("Y", camera.up.y, -2, 2, 435);
        slider("Z", camera.up.z, -2, 2, 460);

        // Distância de projeção
        GuiLabel({panelX(15), panelY(490), 310, 20}, "Distancia de projecao");

        slider("d", camera.d, 1, 500, 515);

        // Janela de projeção
        GuiLabel({panelX(15), panelY(545), 310, 20}, "Janela de projecao");

        slider("X min", camera.xmin, -200, 0, 570);
        slider("X max", camera.xmax, 0, 200, 595);
        slider("Y min", camera.ymin, -200, 0, 620);
        slider("Y max", camera.ymax, 0, 200, 645);

        EndScissorMode();

        if (camera_changed) needs_render = true;

        EndDrawing();

        // Renderiza em tempo real (ligado) ou quando o mouse é solto (desligado)
        if (needs_render && (realtime_render || !IsMouseButtonDown(MOUSE_BUTTON_LEFT))) {
            render();
            UpdateTexture(texture, pixels.data());
            needs_render = false;
        }
    }

    UnloadTexture(texture);
    CloseWindow();

    return 0;
}
