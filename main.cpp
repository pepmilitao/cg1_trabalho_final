#include "general_utils/vec3.hpp"

#include "scene_utils/eye.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "scenes/biblioteca.hpp"

#include <raylib.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

// Materiais
cg::Vec3 k_brown{0.34, 0.18, 0.13};
cg::Vec3 k_dark_brown{0.07, 0.04, 0.03};
cg::Vec3 k_red{0.8, 0.2, 0.2};
cg::Vec3 k_green{0.2, 0.8, 0.2};
cg::Vec3 k_blue{0.2, 0.2, 0.8};
cg::Vec3 k_white{0.8, 0.8, 0.8};
cg::Vec3 k_black{0, 0, 0};
cg::Vec3 k_purple{0.6, 0.1, 0.8};
cg::Vec3 k_esp_paredes{0.03, 0.03, 0.03};
double alpha_paredes = 1.0;

int main() {
    SetTraceLogLevel(TraceLogLevel::LOG_NONE);
    // Câmera
    cg::Eye camera;

    camera.eye = {500, 200, 980};
    camera.at = {500, 0, 0};
    camera.up = {0, 1, 0};

    camera.width_res = 800;
    camera.height_res = 600;

    camera.xmin = -100;
    camera.xmax = 100;
    camera.ymin = -75;
    camera.ymax = 75;

    camera.d = 100;
    camera.projection = cg::ProjectionType::PERSPECTIVE;

    // Cenário
    cg::World world;
    cg::Biblioteca scene(world);

    // Renderização
    std::vector<cg::SurfaceProperties> frame(static_cast<std::size_t>(camera.width_res) *
                                             camera.height_res);
    auto start = std::chrono::high_resolution_clock::now();
    camera.renderFrame(world, frame);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "Render time: " << elapsed << " ms | "
              << "FPS estimado: " << 1000.0 / elapsed << '\n';

    // Conversão para RGBA
    std::vector<::Color> pixels(static_cast<std::size_t>(camera.width_res) * camera.height_res);

    auto toByte = [](double value) -> unsigned char {
        return static_cast<unsigned char>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
    };

    for (int i = 0; i < camera.height_res; ++i) {
        for (int j = 0; j < camera.width_res; ++j) {
            const auto& color = frame[static_cast<std::size_t>(i) * camera.width_res + j].k_dif;

            pixels[static_cast<std::size_t>(i) * camera.width_res + j] = {
                toByte(color.x), toByte(color.y), toByte(color.z), 255};
        }
    }

    // Exibição com raylib
    InitWindow(camera.width_res, camera.height_res, "CG1");

    if (!IsWindowReady()) {
        return 1;
    }

    SetTargetFPS(60);

    Image image = {pixels.data(), camera.width_res, camera.height_res, 1,
                   PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};

    Texture2D texture = LoadTextureFromImage(image);

    while (!WindowShouldClose()) {
        // Picking
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            if (mouse.x >= 0 && mouse.x < camera.width_res && mouse.y >= 0 &&
                mouse.y < camera.height_res) {

                int j = static_cast<int>(mouse.x);
                int i = static_cast<int>(mouse.y);

                auto selected = camera.pick(i, j, world);

                if (selected) {
                    // Altera a cor do objeto selecionado
                    selected->setColor(cg::SurfaceProperties(k_purple, k_black, k_purple, 1.0));

                    // Renderiza novamente a cena
                    camera.renderFrame(world, frame);

                    // Atualiza os pixels
                    for (int y = 0; y < camera.height_res; ++y) {
                        for (int x = 0; x < camera.width_res; ++x) {
                            const auto& color =
                                frame[static_cast<std::size_t>(y) * camera.width_res + x].k_dif;

                            pixels[static_cast<std::size_t>(y) * camera.width_res + x] = {
                                toByte(color.x), toByte(color.y), toByte(color.z), 255};
                        }
                    }

                    // Atualiza a textura da GPU
                    UpdateTexture(texture, pixels.data());
                }
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);
        DrawTexture(texture, 0, 0, WHITE);

        EndDrawing();
    }

    UnloadTexture(texture);
    CloseWindow();

    return 0;
}
