#include "general_utils/mat4.hpp"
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

void inline drawSlider(const char* label, double& value, double min, double max, int y,
                       Rectangle* scroll_view, Vector2* scroll, bool& camera_changed) {
    char value_text[32];
    std::snprintf(value_text, sizeof(value_text), "%.2f", value);

    float updated = static_cast<float>(value);

    float panel_x = scroll_view->x + 40;
    float panel_y = scroll_view->y + y + scroll->y;

    GuiSliderBar({panel_x, panel_y, 300, 20}, label, value_text, &updated, static_cast<float>(min),
                 static_cast<float>(max));

    if (std::abs(updated - value) > 0.001) {
        value = updated;
        camera_changed = true;
    }
}

bool inline drawCameraConfigs(cg::Eye* camera, Vector2* scroll, Rectangle* scroll_view,
                              Rectangle* scroll_content) {
    int projection_option = static_cast<int>(camera->projection);

    // Painel do raygui
    GuiScrollPanel({510, 40, 400, 450}, "Controles da camera", *scroll_content, scroll,
                   scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view->x), static_cast<int>(scroll_view->y),
                     static_cast<int>(scroll_view->width), static_cast<int>(scroll_view->height));

    bool camera_changed = false;

    auto panelY = [&](float y) { return scroll_view->y + y + scroll->y; };

    auto panelX = [&](float x) { return scroll_view->x + x; };

    // Tipo de projeção
    GuiLabel({panelX(15), panelY(15), 300, 20}, "Projecao");

    GuiToggleGroup({panelX(15), panelY(40), 350, 25}, "Perspectiva\nOrtografica\nObliqua",
                   &projection_option);

    static int previous_projection = projection_option;

    if (projection_option != previous_projection) {
        previous_projection = projection_option;
        camera->projection = static_cast<cg::ProjectionType>(projection_option);
        camera_changed = true;
    }

    // Posição da câmera
    GuiLabel({panelX(15), panelY(135), 310, 20}, "Posicao (eye)");

    // Posição da câmera (eye)
    drawSlider("X", camera->eye.x, 0, 1000, 160, scroll_view, scroll, camera_changed);
    drawSlider("Y", camera->eye.y, 0, 1000, 185, scroll_view, scroll, camera_changed);
    drawSlider("Z", camera->eye.z, 0, 1000, 210, scroll_view, scroll, camera_changed);

    // Ponto observado (at)
    GuiLabel({panelX(15), panelY(250), 310, 20}, "Ponto observado (at)");

    drawSlider("X", camera->at.x, 0, 1000, 275, scroll_view, scroll, camera_changed);
    drawSlider("Y", camera->at.y, 0, 1000, 300, scroll_view, scroll, camera_changed);
    drawSlider("Z", camera->at.z, 0, 1000, 325, scroll_view, scroll, camera_changed);

    // Vetor vertical (up)
    GuiLabel({panelX(15), panelY(355), 310, 20}, "Vetor vertical (up)");

    drawSlider("X", camera->up.x, -2, 2, 380, scroll_view, scroll, camera_changed);
    drawSlider("Y", camera->up.y, -2, 2, 405, scroll_view, scroll, camera_changed);
    drawSlider("Z", camera->up.z, -2, 2, 430, scroll_view, scroll, camera_changed);

    // Distância de projeção
    GuiLabel({panelX(15), panelY(460), 310, 20}, "Distancia de projecao");

    drawSlider("d", camera->d, 1, 500, 485, scroll_view, scroll, camera_changed);

    // Janela de projeção
    GuiLabel({panelX(15), panelY(515), 310, 20}, "Janela de projecao");

    drawSlider("X min", camera->xmin, -200, 0, 540, scroll_view, scroll, camera_changed);
    drawSlider("X max", camera->xmax, 0, 200, 565, scroll_view, scroll, camera_changed);
    drawSlider("Y min", camera->ymin, -200, 0, 590, scroll_view, scroll, camera_changed);
    drawSlider("Y max", camera->ymax, 0, 200, 615, scroll_view, scroll, camera_changed);

    EndScissorMode();

    return camera_changed;
}

struct TransformConfig {
    cg::Vec3 translation{0, 0, 0};
    cg::Vec3 rotation{0, 0, 0};
    cg::Vec3 scale{1, 1, 1};
};

bool drawTransformationConfigs(TransformConfig* transform, Vector2* scroll, Rectangle* scroll_view,
                               Rectangle* scroll_content) {
    GuiScrollPanel({510, 40, 400, 450}, "Transformações", *scroll_content, scroll, scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view->x), static_cast<int>(scroll_view->y),
                     static_cast<int>(scroll_view->width), static_cast<int>(scroll_view->height));

    bool transform_changed = false;

    auto panelY = [&](float y) { return scroll_view->y + y + scroll->y; };

    auto panelX = [&](float x) { return scroll_view->x + x; };

    // Translação
    GuiLabel({panelX(15), panelY(15), 310, 20}, "Translacao");

    drawSlider("X", transform->translation.x, -500, 500, 40, scroll_view, scroll,
               transform_changed);
    drawSlider("Y", transform->translation.y, -500, 500, 65, scroll_view, scroll,
               transform_changed);
    drawSlider("Z", transform->translation.z, -500, 500, 90, scroll_view, scroll,
               transform_changed);

    // Rotação
    GuiLabel({panelX(15), panelY(135), 310, 20}, "Rotacao XYZ (graus)");

    drawSlider("X", transform->rotation.x, -180, 180, 160, scroll_view, scroll, transform_changed);
    drawSlider("Y", transform->rotation.y, -180, 180, 185, scroll_view, scroll, transform_changed);
    drawSlider("Z", transform->rotation.z, -180, 180, 210, scroll_view, scroll, transform_changed);

    // TODO: Rotação em torno do próprio eixo

    // Escala
    GuiLabel({panelX(15), panelY(255), 310, 20}, "Escala");

    drawSlider("X", transform->scale.x, 0.1, 5, 280, scroll_view, scroll, transform_changed);
    drawSlider("Y", transform->scale.y, 0.1, 5, 305, scroll_view, scroll, transform_changed);
    drawSlider("Z", transform->scale.z, 0.1, 5, 330, scroll_view, scroll, transform_changed);

    transform_changed &= GuiButton({panelX(15), panelY(375), 355, 20}, "Aplicar mudanças?");

    EndScissorMode();

    return transform_changed;
}

cg::Mat4 buildTransform(const TransformConfig& transform) {
    cg::Vec3 rotation{transform.rotation.x * M_PI / 180.0, transform.rotation.y * M_PI / 180.0,
                      transform.rotation.z * M_PI / 180.0};

    cg::Mat4 T = cg::Mat4::translation(transform.translation.x, transform.translation.y,
                                       transform.translation.z);

    cg::Mat4 R = cg::Mat4::rotationZ(rotation.z) * cg::Mat4::rotationY(rotation.y) *
                 cg::Mat4::rotationX(rotation.x);

    cg::Mat4 S = cg::Mat4::scale(transform.scale.x, transform.scale.y, transform.scale.z);

    return T * R * S;
}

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
    int aba = 0;
    bool camera_changed = false;
    bool transformation_made = false;
    TransformConfig transform_config;
    Vector2 scroll = {0, 0};
    Rectangle scroll_view;
    Rectangle scroll_content = {0, 0, 380, 700};
    int selected;

    while (!WindowShouldClose()) {
        // Picking: somente na região da imagem
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            if (mouse.x >= 0 && mouse.x < camera.width_res && mouse.y >= 0 &&
                mouse.y < camera.height_res) {

                int j = static_cast<int>(mouse.x);
                int i = static_cast<int>(mouse.y);

                selected = camera.pick(i, j, world);
            }
        }

        BeginDrawing();

        ClearBackground(GRAY);

        // Imagem renderizada
        DrawTexture(texture, 0, 0, WHITE);

        GuiToggleGroup({510, 10, 100, 20}, "Camera;Transformações", &aba);

        switch (aba) {
        case 0:
            camera_changed = drawCameraConfigs(&camera, &scroll, &scroll_view, &scroll_content);
            break;
        case 1:
            transformation_made = drawTransformationConfigs(&transform_config, &scroll,
                                                            &scroll_view, &scroll_content);
        }

        // Renderização
        if (camera_changed) {
            render();
            UpdateTexture(texture, pixels.data());
        }
        if (transformation_made) {
        }
        EndDrawing();
    }

    UnloadTexture(texture);
    CloseWindow();

    return 0;
}
