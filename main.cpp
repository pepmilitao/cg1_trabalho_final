#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"

#include "material_utils/color.hpp"
#include "material_utils/texture.hpp"
#include "material_utils/texture_material.hpp"
#include "scene_utils/eye.hpp"
#include "scene_utils/light.hpp"
#include "scene_utils/world.hpp"

#include "shapes/box.hpp"
#include "shapes/cilinder.hpp"
#include "shapes/cone.hpp"
#include "shapes/plane.hpp"

#include <raylib.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    // Câmera
    cg::Vec3 eye{500, 100, 380};
    cg::Vec3 at{100, 100, 100};
    cg::Vec3 up{0, 1, 0};

    cg::Eye camera(eye, at, up);
    camera.setResolution(800, 600);
    camera.setProjection(cg::ProjectionType::PERSPECTIVE);
    camera.setFocalDistance(200.0);

    // Cenário
    cg::World world;

    // Componentes dos materiais
    cg::Vec3 k_brown{0.34, 0.18, 0.13};
    cg::Vec3 k_dark_brown{0.07, 0.04, 0.03};
    cg::Vec3 k_red{0.8, 0.2, 0.2};
    cg::Vec3 k_blue{0.2, 0.2, 0.8};
    cg::Vec3 k_white{0.8, 0.8, 0.8};
    cg::Vec3 k_black{0, 0, 0};
    cg::Vec3 k_purple{0.6, 0.1, 0.8};
    auto cat = std::make_shared<cg::Texture>("cat.png");

    // Plano X (YZ) - Parede
    auto plane_x = std::make_shared<cg::Plane>();
    plane_x->setKnownPoint({0, 0, 0});
    plane_x->setNormal({1, 0, 0});
    plane_x->setMaterial(cg::Color{k_brown, k_white, k_brown, 10.0});

    // Plano X (YZ) - Parede paralela
    auto plane_x2 = std::make_shared<cg::Plane>();
    plane_x2->setKnownPoint({1000, 0, 0});
    plane_x2->setNormal({-1, 0, 0});
    plane_x2->setMaterial(cg::Color{k_brown, k_white, k_brown, 10.0});

    // Plano Y (XZ) - Chão
    auto plane_y = std::make_shared<cg::Plane>();
    plane_y->setKnownPoint({0, 0, 0});
    plane_y->setNormal({0, 1, 0});
    plane_y->setMaterial(cg::Color{k_dark_brown, k_black, k_dark_brown, 10.0});

    // Plano Y (XZ) - Teto
    auto plane_y2 = std::make_shared<cg::Plane>();
    plane_y2->setKnownPoint({0, 400, 0});
    plane_y2->setNormal({0, -1, 0});
    plane_y2->setMaterial(cg::Color{k_brown, k_white, k_brown, 10.0});

    // Plano Z (XY) - Parede
    auto plane_z = std::make_shared<cg::Plane>();
    plane_z->setKnownPoint({0, 0, 0});
    plane_z->setNormal({0, 0, 1});
    plane_z->setMaterial(cg::Color{k_brown, k_white, k_brown, 10.0});

    // Plano Z (XY) - Parede paralela
    auto plane_z2 = std::make_shared<cg::Plane>();
    plane_z2->setKnownPoint({0, 0, 1000});
    plane_z2->setNormal({0, 0, -1});
    plane_z2->setMaterial(cg::Color{k_brown, k_white, k_brown, 10.0});

    // Caixa
    auto box = std::make_shared<cg::Box>(100.0, 200.0, 40.0);
    box->setMaterial(cg::Color{k_red, k_white, k_red, 20.0});

    cg::Mat4 model = cg::Mat4::translation(100, 100, 100) * cg::Mat4::rotationY(M_PI / 4.0);

    auto transformed_box = box->transformed(model);

    model = cg::Mat4::translation(100, 0, 50);

    auto transformed_box2 = transformed_box->transformed(model);
    auto transformed_box3 = transformed_box2->transformed(model);
    auto transformed_box4 = transformed_box3->transformed(model);
    auto transformed_box5 = transformed_box4->transformed(model);

    auto cylinder = std::make_shared<cg::Cilinder>();
    cylinder->setRadius(50);
    cylinder->setCenterBase({100, 0, 100});
    cylinder->setDirection({0, 1, 0});
    cylinder->setHeight(150);
    cylinder->setCenterTop({100, 150, 100});
    cylinder->setIsBase(true);
    cylinder->setIsTop(true);
    // cylinder->setMaterial(cg::Color{k_blue, k_white, k_blue, 20.0});
    cylinder->setMaterial(
        std::make_shared<cg::TextureMaterial>(cat, cg::Color{k_white, k_white, k_black, 20.0}));

    auto cone = std::make_shared<cg::Cone>();
    cone->setRadius(50);
    cone->setCenterBase({300, 0, 100});
    cone->setDirection({0, 1, 0});
    cone->setHeight(150);
    cone->setVertice({300, 150, 100});
    cone->setIsBase(true);
    cone->setMaterial(cg::Color{k_red, k_white, k_red, 20.0});

    // Luz
    auto light = std::make_shared<cg::Light>(cg::Vec3{500, 190, 500}, cg::Vec3{0.8, 0.8, 0.8});

    // Montagem do mundo
    world.addObject(plane_x);
    world.addObject(plane_x2);
    world.addObject(plane_y);
    world.addObject(plane_y2);
    world.addObject(plane_z);
    world.addObject(plane_z2);
    // world.addObject(cylinder);
    // world.addObject(cone);

    world.addObject(transformed_box);
    // world.addObject(transformed_box2);
    // world.addObject(transformed_box3);
    // world.addObject(transformed_box4);
    // world.addObject(transformed_box5);

    world.addLight(light);
    world.setAmbientLight({0.3, 0.3, 0.3});

    // Frame renderizado
    std::vector<std::vector<cg::Color>> frame;

    // Conversão de cor para byte
    auto toByte = [](double value) -> unsigned char {
        return static_cast<unsigned char>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
    };

    // Conversão do frame para RGBA
    auto updatePixels = [&]() {
        std::vector<::Color> pixels(camera.width_res * camera.height_res);

        for (int i = 0; i < camera.height_res; ++i) {
            for (int j = 0; j < camera.width_res; ++j) {
                cg::Vec3 color = frame[i][j].getDiffuse();

                pixels[i * camera.width_res + j] = {toByte(color.x), toByte(color.y),
                                                    toByte(color.z), 255};
            }
        }

        return pixels;
    };

    // Renderização inicial
    auto start = std::chrono::high_resolution_clock::now();

    frame = camera.renderFrame(world);

    auto end = std::chrono::high_resolution_clock::now();

    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Render time: " << elapsed << " ms | "
              << "FPS estimado: " << 1000.0 / elapsed << '\n';

    auto pixels = updatePixels();

    // Exibição com raylib
    InitWindow(camera.width_res, camera.height_res, "CG1");

    if (!IsWindowReady())
        return 1;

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
                    // Altera o material do objeto selecionado.
                    selected->setMaterial(cg::Color{k_purple, k_black, k_purple, 1.0});

                    // Renderiza novamente.
                    frame = camera.renderFrame(world);

                    // Atualiza os pixels.
                    pixels = updatePixels();

                    // Atualiza a textura da GPU.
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
