#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"

#include "scene_utils/eye.hpp"
#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/box.hpp"
#include "shapes/plane.hpp"
#include "shapes/sphere.hpp"

#include <raylib.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    // Câmera
    cg::Vec3 eye{200, 200, 200};
    cg::Vec3 at{100, 100, 100};
    cg::Vec3 up{0, 1, 0};

    cg::Eye camera(eye, at, up);
    camera.setResolution(800, 600);
    camera.setProjection(cg::ProjectionType::PERSPECTIVE);

    cg::World world;

    // Materiais
    cg::Vec3 k_red{0.8, 0.2, 0.2};
    cg::Vec3 k_green{0.2, 0.8, 0.2};
    cg::Vec3 k_blue{0.2, 0.2, 0.8};
    cg::Vec3 k_white{0.8, 0.8, 0.8};
    cg::Vec3 k_black{0, 0, 0};
    cg::Vec3 k_purple{0.6, 0.1, 0.8};

    // Plano X (YZ) - Vermelho
    auto plane_x = std::make_shared<cg::Plane>();
    plane_x->setKnownPoint({0, 0, 0});
    plane_x->setNormal({1, 0, 0});
    plane_x->setColor(cg::SurfaceProperties(k_red, k_black, k_red, 1.0));

    // Plano Y (XZ) - Verde
    auto plane_y = std::make_shared<cg::Plane>();
    plane_y->setKnownPoint({0, 0, 0});
    plane_y->setNormal({0, 1, 0});
    plane_y->setColor(cg::SurfaceProperties(k_green, k_black, k_green, 1.0));

    // Plano Z (XY) - Azul
    auto plane_z = std::make_shared<cg::Plane>();
    plane_z->setKnownPoint({0, 0, 0});
    plane_z->setNormal({0, 0, 1});
    plane_z->setColor(cg::SurfaceProperties(k_blue, k_black, k_blue, 1.0));

    // Esfera
    // auto sphere = std::make_shared<cg::Sphere>();
    // sphere->setRadius(20.0);
    // sphere->setCenter({100, 100, 100});
    // sphere->setColor(cg::SurfaceProperties(k_white, k_white, k_white, 20.0));

    // Caixa
    auto box = std::make_shared<cg::Box>(80.0, 40.0, 60.0);
    box->setColor(cg::SurfaceProperties(k_white, k_white, k_white, 20.0));
    cg::Mat4 model = cg::Mat4::translation(100, 100, 100) * cg::Mat4::rotationY(M_PI / 4.0) *
                     cg::Mat4::scale(2.0, 1.0, 1.0);
    auto transformed_box = box->transformed(model);

    // Luz
    auto light = std::make_shared<cg::Light>(cg::Vec3{300, 400, 300}, cg::Vec3{0.8, 0.8, 0.8});

    // Montagem do mundo
    world.addObject(plane_x);
    world.addObject(plane_y);
    world.addObject(plane_z);
    // world.addObject(sphere);
    world.addObject(transformed_box);

    world.addLight(light);
    world.setAmbientLight({0.3, 0.3, 0.3});

    // Renderização
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::vector<cg::SurfaceProperties>> frame = camera.renderFrame(world);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "Render time: " << elapsed << " ms | "
              << "FPS estimado: " << 1000.0 / elapsed << '\n';

    // Conversão para RGBA
    std::vector<::Color> pixels(camera.width_res * camera.height_res);

    auto toByte = [](double value) -> unsigned char {
        return static_cast<unsigned char>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
    };

    for (int i = 0; i < camera.height_res; ++i) {
        for (int j = 0; j < camera.width_res; ++j) {
            cg::Vec3 color = frame[i][j].k_dif;

            pixels[i * camera.width_res + j] = {toByte(color.x), toByte(color.y), toByte(color.z),
                                                255};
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
                    frame = camera.renderFrame(world);

                    // Atualiza os pixels
                    for (int y = 0; y < camera.height_res; ++y) {
                        for (int x = 0; x < camera.width_res; ++x) {
                            cg::Vec3 color = frame[y][x].k_dif;

                            pixels[y * camera.width_res + x] = {toByte(color.x), toByte(color.y),
                                                                toByte(color.z), 255};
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
