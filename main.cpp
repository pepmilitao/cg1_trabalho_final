#include "general_utils/mat4.hpp"
#include "scene_utils/eye.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"
#include "scenes/biblioteca.hpp"
#include "scenes/dinner.hpp"
#include "scenes/pool.hpp"
#include "scenes/sphere.hpp"
#include "shapes/group.hpp"

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#include <raylib.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

// ==================== TEXTURE LOADING ====================
std::shared_ptr<cg::Texture> loadTexture(const char* path) {
    Image image = LoadImage(path);

    if (image.data == nullptr)
        return nullptr;

    Color* colors = LoadImageColors(image);

    auto texture = std::make_shared<cg::Texture>();
    texture->width = image.width;
    texture->height = image.height;
    texture->pixels.reserve(static_cast<std::size_t>(image.width) * image.height);

    for (int k = 0; k < image.width * image.height; ++k) {
        texture->pixels.push_back({colors[k].r / 255.0, colors[k].g / 255.0, colors[k].b / 255.0});
    }

    UnloadImageColors(colors);
    UnloadImage(image);
    return texture;
}

// ==================== UI HELPERS ====================
bool drawSlider(const char* label, double& value, double min, double max, float x, float y) {
    char value_text[32];
    std::snprintf(value_text, sizeof(value_text), "%.2f", value);

    float updated = static_cast<float>(value);

    GuiSliderBar({x, y, 300, 20}, label, value_text, &updated, static_cast<float>(min),
                 static_cast<float>(max));

    if (std::abs(updated - value) > 0.001) {
        value = updated;
        return true;
    }

    return false;
}

// ==================== CAMERA PANEL ====================
bool drawCameraConfigs(cg::Eye& camera, Vector2& scroll, Rectangle& scroll_view,
                       Rectangle& scroll_content) {
    scroll_content = {0, 0, 380, 680};

    GuiScrollPanel({510, 40, 400, 490}, "Controles da camera", scroll_content, &scroll,
                   &scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view.x), static_cast<int>(scroll_view.y),
                     static_cast<int>(scroll_view.width), static_cast<int>(scroll_view.height));

    Vector2 mouse = GetMousePosition();
    bool mouseInsidePanel = CheckCollisionPointRec(mouse, scroll_view);

    if (!mouseInsidePanel)
        GuiLock();

    auto panelY = [&](float y) { return scroll_view.y + y + scroll.y; };
    auto panelX = [&](float x) { return scroll_view.x + x; };

    bool camera_changed = false;

    // Projeção
    GuiLabel({panelX(15), panelY(10), 350, 20}, "Projecao");

    int projection_option = static_cast<int>(camera.projection);

    GuiToggleGroup({panelX(15), panelY(35), 70, 25}, "Perspectiva;Ortografica;Obliqua",
                   &projection_option);

    if (projection_option != static_cast<int>(camera.projection)) {
        camera.projection = static_cast<cg::ProjectionType>(projection_option);
        camera_changed = true;
    }

    // Posição
    GuiLabel({panelX(15), panelY(80), 350, 20}, "Posicao (eye)");

    camera_changed |= drawSlider("X", camera.eye.x, 0, 1000, panelX(40), panelY(105));
    camera_changed |= drawSlider("Y", camera.eye.y, 0, 1000, panelX(40), panelY(130));
    camera_changed |= drawSlider("Z", camera.eye.z, 0, 1000, panelX(40), panelY(155));

    // Ponto observado
    GuiLabel({panelX(15), panelY(195), 350, 20}, "Ponto observado (at)");

    camera_changed |= drawSlider("X", camera.at.x, 0, 1000, panelX(40), panelY(220));
    camera_changed |= drawSlider("Y", camera.at.y, 0, 1000, panelX(40), panelY(245));
    camera_changed |= drawSlider("Z", camera.at.z, 0, 1000, panelX(40), panelY(270));

    // Vetor vertical
    GuiLabel({panelX(15), panelY(310), 350, 20}, "Vetor vertical (up)");

    camera_changed |= drawSlider("X", camera.up.x, -2, 2, panelX(40), panelY(335));
    camera_changed |= drawSlider("Y", camera.up.y, -2, 2, panelX(40), panelY(360));
    camera_changed |= drawSlider("Z", camera.up.z, -2, 2, panelX(40), panelY(385));

    // Distância de projeção
    GuiLabel({panelX(15), panelY(425), 350, 20}, "Distancia de projecao");

    camera_changed |= drawSlider("d", camera.d, 1, 500, panelX(40), panelY(450));

    // Janela de projeção
    GuiLabel({panelX(15), panelY(490), 350, 20}, "Janela de projecao");

    camera_changed |= drawSlider("X min", camera.xmin, -200, 0, panelX(40), panelY(515));
    camera_changed |= drawSlider("X max", camera.xmax, 0, 200, panelX(40), panelY(540));
    camera_changed |= drawSlider("Y min", camera.ymin, -200, 0, panelX(40), panelY(565));
    camera_changed |= drawSlider("Y max", camera.ymax, 0, 200, panelX(40), panelY(590));

    GuiUnlock();
    EndScissorMode();

    return camera_changed;
}

// ==================== TRANSFORM PANEL ====================
struct TransformConfig {
    cg::Vec3 translation = {0, 0, 0};
    cg::Vec3 rotation = {0, 0, 0};
    cg::Vec3 scale = {1, 1, 1};

    double sh_xy = 0, sh_xz = 0, sh_yx = 0, sh_yz = 0, sh_zx = 0, sh_zy = 0;

    bool reflect_xy = false, reflect_xz = false, reflect_yz = false;

    bool use_ray_axis = false;
    bool use_ray_normal = false;
    cg::Ray3D axis_ray;
};

bool drawTransformationConfigs(TransformConfig& config, Vector2& scroll, Rectangle& scroll_view,
                               Rectangle& scroll_content, const std::string& selection_info) {
    scroll_content = {0, 0, 380, 1260};
    GuiScrollPanel({510, 40, 400, 490}, "Transformacoes matriciais", scroll_content, &scroll,
                   &scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view.x), static_cast<int>(scroll_view.y),
                     static_cast<int>(scroll_view.width), static_cast<int>(scroll_view.height));

    Vector2 mouse = GetMousePosition();
    bool mouseInsidePanel = CheckCollisionPointRec(mouse, scroll_view);

    if (!mouseInsidePanel)
        GuiLock();

    auto panelY = [&](float y) { return scroll_view.y + y + scroll.y + 30; };
    auto panelX = [&](float x) { return scroll_view.x + x; };

    // Objeto selecionado
    GuiLabel({panelX(15), panelY(-20), 350, 20}, selection_info.c_str());

    // Translação
    GuiLabel({panelX(15), panelY(15), 310, 20}, "Translacao");

    drawSlider("X", config.translation.x, -500, 500, panelX(40), panelY(45));
    drawSlider("Y", config.translation.y, -500, 500, panelX(40), panelY(70));
    drawSlider("Z", config.translation.z, -500, 500, panelX(40), panelY(95));

    // Rotação
    GuiLabel({panelX(15), panelY(140), 310, 20}, "Rotacao (graus)");

    drawSlider("X", config.rotation.x, -180, 180, panelX(40), panelY(170));
    drawSlider("Y", config.rotation.y, -180, 180, panelX(40), panelY(195));
    drawSlider("Z", config.rotation.z, -180, 180, panelX(40), panelY(220));

    // Escala
    GuiLabel({panelX(15), panelY(265), 310, 20}, "Escala");

    drawSlider("X", config.scale.x, 0.1, 5, panelX(40), panelY(295));
    drawSlider("Y", config.scale.y, 0.1, 5, panelX(40), panelY(320));
    drawSlider("Z", config.scale.z, 0.1, 5, panelX(40), panelY(345));

    // Cisalhamento
    GuiLabel({panelX(15), panelY(390), 310, 20}, "Cisalhamento");

    drawSlider("XY", config.sh_xy, -2, 2, panelX(40), panelY(420));
    drawSlider("XZ", config.sh_xz, -2, 2, panelX(40), panelY(445));
    drawSlider("YX", config.sh_yx, -2, 2, panelX(40), panelY(470));
    drawSlider("YZ", config.sh_yz, -2, 2, panelX(40), panelY(495));
    drawSlider("ZX", config.sh_zx, -2, 2, panelX(40), panelY(520));
    drawSlider("ZY", config.sh_zy, -2, 2, panelX(40), panelY(545));

    // Reflexão
    GuiLabel({panelX(15), panelY(585), 310, 20}, "Reflexao");

    GuiCheckBox({panelX(40), panelY(615), 20, 20}, "Plano XY", &config.reflect_xy);
    GuiCheckBox({panelX(40), panelY(645), 20, 20}, "Plano XZ", &config.reflect_xz);
    GuiCheckBox({panelX(40), panelY(675), 20, 20}, "Plano YZ", &config.reflect_yz);

    // Eixo / Normal arbitrário
    GuiLabel({panelX(15), panelY(720), 310, 20}, "Eixo / Normal (ray)");

    GuiCheckBox({panelX(40), panelY(750), 20, 20}, "Usar ray como eixo de rotacao",
                &config.use_ray_axis);
    GuiCheckBox({panelX(40), panelY(780), 20, 20}, "Usar ray como normal de reflexao",
                &config.use_ray_normal);

    drawSlider("Angulo", config.rotation.x, -180, 180, panelX(40), panelY(815));

    GuiLabel({panelX(15), panelY(855), 310, 20}, "Ray origem");
    drawSlider("Ox", config.axis_ray.origin.x, -500, 500, panelX(40), panelY(885));
    drawSlider("Oy", config.axis_ray.origin.y, -500, 500, panelX(40), panelY(910));
    drawSlider("Oz", config.axis_ray.origin.z, -500, 500, panelX(40), panelY(935));

    GuiLabel({panelX(15), panelY(975), 310, 20}, "Ray direcao");
    drawSlider("Dx", config.axis_ray.direction.x, -1, 1, panelX(40), panelY(1005));
    drawSlider("Dy", config.axis_ray.direction.y, -1, 1, panelX(40), panelY(1030));
    drawSlider("Dz", config.axis_ray.direction.z, -1, 1, panelX(40), panelY(1055));

    // Aplicar / Resetar
    bool apply = GuiButton({panelX(40), panelY(1100), 300, 30}, "Aplicar transformacao");
    if (GuiButton({panelX(40), panelY(1140), 300, 30}, "Resetar valores")) {
        config = TransformConfig{};
    }

    GuiUnlock();
    EndScissorMode();

    return apply;
}

// ==================== TRANSFORM BUILDER ====================
cg::Mat4 buildTransform(const TransformConfig& config, bool inverse = false) {
    const double rx = config.rotation.x * DEG2RAD;
    const double ry = config.rotation.y * DEG2RAD;
    const double rz = config.rotation.z * DEG2RAD;

    cg::Mat4 T =
        cg::Mat4::translation(config.translation.x, config.translation.y, config.translation.z);

    cg::Mat4 R;
    if (config.use_ray_axis) {
        cg::Ray3D axis = config.axis_ray;
        axis.direction = axis.direction.norm();
        double angle = config.rotation.x * DEG2RAD;
        R = cg::Mat4::rotation_any(angle, axis);
    } else {
        R = cg::Mat4::rotationZ(rz) * cg::Mat4::rotationY(ry) * cg::Mat4::rotationX(rx);
    }

    cg::Mat4 S = cg::Mat4::scale(config.scale.x, config.scale.y, config.scale.z);

    cg::Mat4 H = cg::Mat4::shearing(config.sh_xy, config.sh_xz, config.sh_yx, config.sh_yz,
                                    config.sh_zx, config.sh_zy);

    cg::Mat4 F;
    if (config.use_ray_normal) {
        F = cg::Mat4::reflection_any(config.axis_ray.direction, config.axis_ray.origin);
    } else {
        F = cg::Mat4::reflection_XYZ(config.reflect_yz, config.reflect_xz, config.reflect_xy);
    }

    if (!inverse)
        return T * R * H * F * S;

    cg::Mat4 T_inv =
        cg::Mat4::translation(-config.translation.x, -config.translation.y, -config.translation.z);

    cg::Mat4 R_inv;
    if (config.use_ray_axis) {
        cg::Ray3D axis = config.axis_ray;
        axis.direction = axis.direction.norm();
        double angle = config.rotation.x * DEG2RAD;
        R_inv = cg::Mat4::rotation_any(-angle, axis);
    } else {
        R_inv = cg::Mat4::rotationX(-rx) * cg::Mat4::rotationY(-ry) * cg::Mat4::rotationZ(-rz);
    }

    cg::Mat4 S_inv =
        cg::Mat4::scale(1.0 / config.scale.x, 1.0 / config.scale.y, 1.0 / config.scale.z);

    cg::Mat4 H_inv = cg::Mat4::invert_linear3x3(H);

    cg::Mat4 F_inv = F;

    return S_inv * F_inv * H_inv * R_inv * T_inv;
}

// ==================== LIGHT PANEL ====================
bool drawLightConfigs(cg::World& world, int& selected_light, Vector2& scroll,
                      Rectangle& scroll_view, Rectangle& scroll_content) {
    static bool light_edit_mode = false;

    scroll_content = {0, 0, 380, 780}; // taller — ambient sliders added at top

    GuiScrollPanel({510, 40, 400, 490}, "Configuracoes de iluminacao", scroll_content, &scroll,
                   &scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view.x), static_cast<int>(scroll_view.y),
                     static_cast<int>(scroll_view.width), static_cast<int>(scroll_view.height));

    Vector2 mouse = GetMousePosition();
    bool mouseInsidePanel = CheckCollisionPointRec(mouse, scroll_view);

    if (!mouseInsidePanel)
        GuiLock();

    auto panelY = [&](float y) { return scroll_view.y + y + scroll.y; };
    auto panelX = [&](float x) { return scroll_view.x + x; };

    bool light_changed = false;

    // ==================== LUZ AMBIENTE (GLOBAL) ====================
    GuiLabel({panelX(15), panelY(15), 310, 20}, "Luz ambiente");

    cg::Vec3 ambient = world.getAmbientLight();

    bool ambient_changed = false;
    ambient_changed |= drawSlider("R", ambient.x, 0, 1, panelX(40), panelY(45));
    ambient_changed |= drawSlider("G", ambient.y, 0, 1, panelX(40), panelY(70));
    ambient_changed |= drawSlider("B", ambient.z, 0, 1, panelX(40), panelY(95));

    if (ambient_changed) {
        world.setAmbientLight(ambient);
        light_changed = true;
    }

    // ==================== LUZES ====================
    if (GuiButton({panelX(15), panelY(135), 150, 25}, "Adicionar luz")) {
        world.addLight(std::make_shared<cg::Light>());
        selected_light = static_cast<int>(world.getLights().size()) - 1;
        light_changed = true;
    }

    const auto& lights = world.getLights();

    if (lights.empty()) {
        selected_light = -1;
        GuiLabel({panelX(15), panelY(175), 300, 20}, "Nenhuma luz cadastrada.");
    } else {
        if (selected_light < 0 || selected_light >= static_cast<int>(lights.size())) {
            selected_light = 0;
        }

        GuiLabel({panelX(15), panelY(175), 80, 20}, "Luz:");

        GuiSpinner({panelX(100), panelY(170), 180, 25}, nullptr, &selected_light, 0,
                   static_cast<int>(lights.size()) - 1, light_edit_mode);

        if (GuiButton({panelX(290), panelY(170), 80, 25}, "Remover")) {
            world.removeLight(selected_light);

            const auto& updated_lights = world.getLights();

            if (updated_lights.empty()) {
                selected_light = -1;
            } else {
                selected_light =
                    std::min(selected_light, static_cast<int>(updated_lights.size()) - 1);
            }

            light_changed = true;
        }

        if (selected_light >= 0 && selected_light < static_cast<int>(world.getLights().size())) {

            cg::Light& light = *world.getLights()[selected_light];

            // Tipo
            GuiLabel({panelX(15), panelY(215), 310, 20}, "Tipo de luz");

            int type = static_cast<int>(light.type);

            if (GuiToggleGroup({panelX(15), panelY(245), 70, 25}, "Pontual;Spot;Direcional",
                               &type) >= 0) {
                if (type != static_cast<int>(light.type)) {
                    light.type = static_cast<cg::LightType>(type);
                    light_changed = true;
                }
            }

            // Posição
            GuiLabel({panelX(15), panelY(290), 310, 20}, "Posicao");

            light_changed |=
                drawSlider("X", light.position.x, -1000, 1000, panelX(40), panelY(320));
            light_changed |=
                drawSlider("Y", light.position.y, -1000, 1000, panelX(40), panelY(345));
            light_changed |=
                drawSlider("Z", light.position.z, -1000, 1000, panelX(40), panelY(370));

            // Intensidade
            GuiLabel({panelX(15), panelY(415), 310, 20}, "Intensidade");

            light_changed |= drawSlider("R", light.intensity.x, 0, 10, panelX(40), panelY(445));
            light_changed |= drawSlider("G", light.intensity.y, 0, 10, panelX(40), panelY(470));
            light_changed |= drawSlider("B", light.intensity.z, 0, 10, panelX(40), panelY(495));

            // Direção
            if (light.type == cg::SPOT || light.type == cg::DIRECT) {
                GuiLabel({panelX(15), panelY(540), 310, 20}, "Direcao");

                light_changed |= drawSlider("X", light.direction.x, -1, 1, panelX(40), panelY(570));
                light_changed |= drawSlider("Y", light.direction.y, -1, 1, panelX(40), panelY(595));
                light_changed |= drawSlider("Z", light.direction.z, -1, 1, panelX(40), panelY(620));
            }

            // Ângulo
            if (light.type == cg::SPOT) {
                GuiLabel({panelX(15), panelY(665), 310, 20}, "Angulo de abertura (graus)");

                double angle_degrees = light.angle / DEG2RAD;

                if (drawSlider("Angulo", angle_degrees, 1, 90, panelX(40), panelY(695))) {
                    light.angle = angle_degrees * DEG2RAD;
                    light_changed = true;
                }
            }
        }
    }

    GuiUnlock();
    EndScissorMode();

    return light_changed;
}

// ==================== RENDER PANEL ====================
void drawRenderConfigs(bool& realtime_render, Vector2& scroll, Rectangle& scroll_view,
                       Rectangle& scroll_content) {
    scroll_content = {0, 0, 380, 300};

    GuiScrollPanel({510, 40, 400, 490}, "Configuracoes de renderizacao", scroll_content, &scroll,
                   &scroll_view);

    BeginScissorMode(static_cast<int>(scroll_view.x), static_cast<int>(scroll_view.y),
                     static_cast<int>(scroll_view.width), static_cast<int>(scroll_view.height));

    Vector2 mouse = GetMousePosition();
    bool mouseInsidePanel = CheckCollisionPointRec(mouse, scroll_view);

    if (!mouseInsidePanel)
        GuiLock();

    auto panelY = [&](float y) { return scroll_view.y + y + scroll.y; };
    auto panelX = [&](float x) { return scroll_view.x + x; };

    GuiLabel({panelX(15), panelY(15), 310, 20}, "Modo de renderizacao");

    GuiCheckBox({panelX(15), panelY(45), 20, 20}, "Renderizar em tempo real", &realtime_render);

    GuiUnlock();
    EndScissorMode();
}

// ==================== MAIN ====================
int main() {
    SetTraceLogLevel(TraceLogLevel::LOG_NONE);

    // Câmera
    cg::Eye camera;
    camera.eye = {350, 230, 460};
    camera.at = {350, 100, 350};
    camera.up = {0, 1, 0};

    // Cenário
    cg::World world;

    auto wood_texture = loadTexture("textures/wood.png");
    cg::Pool scene(world, wood_texture);

    // Buffers
    const std::size_t frame_size = static_cast<std::size_t>(camera.width_res) * camera.height_res;

    std::vector<cg::SurfaceProperties> frame(frame_size);
    std::vector<::Color> pixels(frame_size);

    auto toByte = [](double value) -> unsigned char {
        return static_cast<unsigned char>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
    };

    auto updatePixels = [&]() {
        for (int i = 0; i < camera.height_res; ++i) {
            for (int j = 0; j < camera.width_res; ++j) {
                const std::size_t index = static_cast<std::size_t>(i) * camera.width_res + j;
                const auto& color = frame[index].k_dif;
                pixels[index] = {toByte(color.x), toByte(color.y), toByte(color.z), 255};
            }
        }
    };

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

    if (!IsWindowReady())
        return 1;

    SetTargetFPS(60);

    Image image = {pixels.data(), camera.width_res, camera.height_res, 1,
                   PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};

    Texture2D texture = LoadTextureFromImage(image);

    // Estado da interface
    Vector2 scroll_camera = {0, 0};
    Vector2 scroll_transform = {0, 0};
    Vector2 scroll_light = {0, 0};
    Vector2 scroll_render = {0, 0};

    Rectangle scroll_view;
    Rectangle scroll_content = {0, 0, 380, 820};

    TransformConfig transform_config;
    int selected_idx = -1;
    int selected_light = 0;

    int aba = 0;
    bool realtime_render = false;
    bool needs_render = false;

    while (!WindowShouldClose()) {
        // Picking
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            if (mouse.x >= 0 && mouse.x < camera.width_res && mouse.y >= 0 &&
                mouse.y < camera.height_res) {

                int j = static_cast<int>(mouse.x);
                int i = static_cast<int>(mouse.y);

                selected_idx = camera.pick(i, j, world);

                if (selected_idx >= 0)
                    std::cout << selected_idx << "\n";
            }
        }

        BeginDrawing();
        ClearBackground(GRAY);

        DrawTexture(texture, 0, 0, WHITE);

        // Abas
        GuiToggleGroup({510, 10, 98, 20}, "Camera;Transformações;Luz;Render", &aba);

        std::string selection_info = "Nenhum objeto selecionado";

        if (selected_idx >= 0 && selected_idx < static_cast<int>(world.getObjects().size())) {
            selection_info = "Objeto #" + std::to_string(selected_idx) + " - " +
                             world.getObjects()[selected_idx]->typeName();
        }

        switch (aba) {
        case 0:
            needs_render |= drawCameraConfigs(camera, scroll_camera, scroll_view, scroll_content);
            break;

        case 1:
            if (drawTransformationConfigs(transform_config, scroll_transform, scroll_view,
                                          scroll_content, selection_info)) {
                if (selected_idx >= 0) {
                    auto obj = world.getObjects()[selected_idx];

                    cg::Mat4 T = buildTransform(transform_config);

                    bool uses_inv_matrix = dynamic_cast<cg::Sphere*>(obj.get()) != nullptr ||
                                           dynamic_cast<cg::Cilinder*>(obj.get()) != nullptr ||
                                           dynamic_cast<cg::Group*>(obj.get()) != nullptr ||
                                           dynamic_cast<cg::Cone*>(obj.get()) != nullptr;

                    cg::Mat4 delta =
                        uses_inv_matrix ? buildTransform(transform_config, /*inverse=*/true) : T;

                    if (dynamic_cast<cg::Group*>(obj.get()) != nullptr)
                        dynamic_cast<cg::Group*>(obj.get())->inverse_matrix = T;

                    auto transformed = obj->transformed(delta);
                    world.setObject(transformed, selected_idx);
                    needs_render = true;
                }
            }
            break;

        case 2:
            needs_render |=
                drawLightConfigs(world, selected_light, scroll_light, scroll_view, scroll_content);
            break;

        case 3:
            drawRenderConfigs(realtime_render, scroll_render, scroll_view, scroll_content);
            break;
        }

        EndDrawing();

        // Renderiza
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
