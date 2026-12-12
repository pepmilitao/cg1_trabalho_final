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
    cg::Vec3 eye{500, 100, 980};
    cg::Vec3 at{100, 100, 100};
    cg::Vec3 up{0, 1, 0};

    cg::Eye camera(eye, at, up);
    camera.setResolution(800, 600);
    camera.setProjection(cg::ProjectionType::PERSPECTIVE);
    camera.setFocalDistance(200.0);

    // Cenário
    cg::World world;

    // Materiais
    cg::Vec3 k_brown{0.34, 0.18, 0.13};
    cg::Vec3 k_dark_brown{0.07, 0.04, 0.03};
    cg::Vec3 k_red{0.8, 0.2, 0.2};
    cg::Vec3 k_green{0.2, 0.8, 0.2};
    cg::Vec3 k_blue{0.2, 0.2, 0.8};
    cg::Vec3 k_white{0.8, 0.8, 0.8};
    cg::Vec3 k_black{0, 0, 0};
    cg::Vec3 k_purple{0.6, 0.1, 0.8};

    // Plano X (YZ) - Parede
    auto plane_x = std::make_shared<cg::Plane>();
    plane_x->setKnownPoint({0, 0, 0});
    plane_x->setNormal({1, 0, 0});
    plane_x->setColor(cg::SurfaceProperties(k_brown, k_white, k_brown, 10.0));

    // Plano X (YZ) - Parede paralela
    auto plane_x2 = std::make_shared<cg::Plane>();
    plane_x2->setKnownPoint({1000, 0, 0});
    plane_x2->setNormal({-1, 0, 0});
    plane_x2->setColor(cg::SurfaceProperties(k_brown, k_white, k_brown, 10.0));

    // Plano Y (XZ) - Chão
    auto plane_y = std::make_shared<cg::Plane>();
    plane_y->setKnownPoint({0, 0, 0});
    plane_y->setNormal({0, 1, 0});
    plane_y->setColor(cg::SurfaceProperties(k_dark_brown, k_black, k_dark_brown, 10.0));

    // Plano Y (XZ) - Teto
    auto plane_y2 = std::make_shared<cg::Plane>();
    plane_y2->setKnownPoint({0, 400, 0});
    plane_y2->setNormal({0, -1, 0});
    plane_y2->setColor(cg::SurfaceProperties(k_brown, k_white, k_brown, 10.0));

    // Plano Z (XY) - Parede
    auto plane_z = std::make_shared<cg::Plane>();
    plane_z->setKnownPoint({0, 0, 0});
    plane_z->setNormal({0, 0, 1});
    plane_z->setColor(cg::SurfaceProperties(k_brown, k_white, k_brown, 10.0));

    // Plano Z (XY) - Parede paralela
    auto plane_z2 = std::make_shared<cg::Plane>();
    plane_z2->setKnownPoint({0, 0, 1000});
    plane_z2->setNormal({0, 0, -1});
    plane_z2->setColor(cg::SurfaceProperties(k_brown, k_white, k_brown, 10.0));

    // Caixa
    auto box = std::make_shared<cg::Box>(100.0, 200.0, 40.0);
    box->setColor(cg::SurfaceProperties(k_red, k_white, k_red, 20.0));
    cg::Mat4 model = cg::Mat4::translation(100, 100, 100) * cg::Mat4::rotationY(M_PI / 4.0);
    auto transformed_box = box->transformed(model);
    model = cg::Mat4::translation(100, 0, 50);
    auto transformed_box2 = transformed_box->transformed(model);
    auto transformed_box3 = transformed_box2->transformed(model);
    auto transformed_box4 = transformed_box3->transformed(model);
    auto transformed_box5 = transformed_box4->transformed(model);

    // Luz
    auto light = std::make_shared<cg::Light>(cg::Vec3{500, 190, 500}, cg::Vec3{0.8, 0.8, 0.8});

    // Montagem do mundo
    world.addObject(plane_x);
    world.addObject(plane_x2);
    world.addObject(plane_y);
    world.addObject(plane_y2);
    world.addObject(plane_z);
    world.addObject(plane_z2);
    world.addObject(transformed_box);
    world.addObject(transformed_box2);
    world.addObject(transformed_box3);
    world.addObject(transformed_box4);
    world.addObject(transformed_box5);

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
