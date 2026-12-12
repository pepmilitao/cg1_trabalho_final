#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"

#include "scene_utils/eye.hpp"
#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/box.hpp"
#include "shapes/cilinder.hpp"
#include "shapes/plane.hpp"
#include "shapes/sphere.hpp"

#include <raylib.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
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

void addChair(cg::World& world, const cg::Vec3& position) {
    // Dimensões
    double width = 45.0;
    double depth = 45.0;
    double seat_height = 45.0;
    double seat_thickness = 5.0;
    double backrest_height = 45.0;
    double backrest_thickness = 5.0;
    double leg_radius = 2.5;

    // Materiais
    auto wood = cg::SurfaceProperties(k_brown, k_white, k_dark_brown, 15.0);

    // Assento
    auto seat = std::make_shared<cg::Box>(width, seat_thickness, depth);
    seat->setColor(wood);

    auto seat_model = cg::Mat4::translation(position.x, position.y + seat_height, position.z);

    world.addObject(seat->transformed(seat_model));

    // Encosto
    auto backrest = std::make_shared<cg::Box>(width, backrest_height, backrest_thickness);
    backrest->setColor(wood);

    auto backrest_model =
        cg::Mat4::translation(position.x, position.y + seat_height + backrest_height / 2.0,
                              position.z - depth / 2.0 + backrest_thickness / 2.0);

    world.addObject(backrest->transformed(backrest_model));

    // Pernas
    double leg_height = seat_height - seat_thickness / 2.0;
    double leg_offset_x = width / 2.0 - leg_radius;
    double leg_offset_z = depth / 2.0 - leg_radius;

    auto leg = std::make_shared<cg::Cilinder>();
    leg->setRadius(leg_radius);
    leg->setHeight(leg_height);
    leg->setDirection({0, 1, 0});
    leg->setCenterBase({0, -leg_height / 2.0, 0});
    leg->setCenterTop({0, leg_height / 2.0, 0});
    leg->setColor(wood);

    std::vector<cg::Vec3> leg_positions = {{-leg_offset_x, 0, -leg_offset_z},
                                           {leg_offset_x, 0, -leg_offset_z},
                                           {-leg_offset_x, 0, leg_offset_z},
                                           {leg_offset_x, 0, leg_offset_z}};

    for (const auto& offset : leg_positions) {
        auto model = cg::Mat4::translation(position.x + offset.x, position.y + leg_height / 2.0,
                                           position.z + offset.z);

        world.addObject(leg->transformed(model));
    }
}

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

    // Plano X (YZ) - Parede
    auto plane_x = std::make_shared<cg::Plane>();
    plane_x->setKnownPoint({0, 0, 0});
    plane_x->setNormal({1, 0, 0});
    plane_x->setColor(cg::SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));

    // Plano X (YZ) - Parede paralela
    auto plane_x2 = std::make_shared<cg::Plane>();
    plane_x2->setKnownPoint({1000, 0, 0});
    plane_x2->setNormal({-1, 0, 0});
    plane_x2->setColor(cg::SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));

    // Plano Y (XZ) - Chão
    auto plane_y = std::make_shared<cg::Plane>();
    plane_y->setKnownPoint({0, 0, 0});
    plane_y->setNormal({0, 1, 0});
    plane_y->setColor(cg::SurfaceProperties(k_dark_brown, k_black, k_dark_brown, alpha_paredes));

    // Plano Y (XZ) - Teto
    auto plane_y2 = std::make_shared<cg::Plane>();
    plane_y2->setKnownPoint({0, 400, 0});
    plane_y2->setNormal({0, -1, 0});
    plane_y2->setColor(cg::SurfaceProperties(k_white, k_esp_paredes, k_white, alpha_paredes));

    // Plano Z (XY) - Parede
    auto plane_z = std::make_shared<cg::Plane>();
    plane_z->setKnownPoint({0, 0, 0});
    plane_z->setNormal({0, 0, 1});
    plane_z->setColor(cg::SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));

    // Plano Z (XY) - Parede paralela
    auto plane_z2 = std::make_shared<cg::Plane>();
    plane_z2->setKnownPoint({0, 0, 1000});
    plane_z2->setNormal({0, 0, -1});
    plane_z2->setColor(cg::SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));

    //// Estantes fundo ////
    auto box = std::make_shared<cg::Box>(300.0, 300.0, 60.0);
    box->setColor(cg::SurfaceProperties(k_red, k_white, k_red, 20.0));
    cg::Mat4 model = cg::Mat4::translation(155, 150, 35);
    auto transformed_box1 = box->transformed(model);
    model = cg::Mat4::translation(690, 0, 0) * model;
    auto transformed_box2 = box->transformed(model);

    //// Estantes laterais ////
    auto side_shelf = std::make_shared<cg::Box>(60.0, 300.0, 300.0);
    side_shelf->setColor(cg::SurfaceProperties(k_red, k_white, k_red, 20.0));

    // Estante lateral esquerda
    model = cg::Mat4::translation(35, 150, 500);
    auto transformed_side_box1 = side_shelf->transformed(model);

    // Estante lateral direita
    model = cg::Mat4::translation(965, 150, 500);
    auto transformed_side_box2 = side_shelf->transformed(model);

    //// Mesa ////
    // Dimensões
    double table_width = 180.0;
    double table_depth = 300.0;
    double table_height = 75.0;

    double leg_radius = 5.0;
    double top_height = 10.0;

    // Posição central da mesa
    cg::Vec3 table_position{500, 0, 550};

    // Material
    auto table_material = cg::SurfaceProperties(k_brown, k_white, k_dark_brown, 20.0);

    // Tampo
    auto table_top = std::make_shared<cg::Box>(table_width, top_height, table_depth);

    table_top->setColor(table_material);

    model = cg::Mat4::translation(
        table_position.x, table_position.y + table_height - top_height / 2.0, table_position.z);

    auto transformed_table_top = table_top->transformed(model);

    // Pés
    auto table_leg = std::make_shared<cg::Cilinder>();

    table_leg->setRadius(leg_radius);
    table_leg->setHeight(table_height - top_height);
    table_leg->setDirection({0, 1, 0});
    table_leg->setColor(cg::SurfaceProperties(k_dark_brown, k_white, k_dark_brown, 15.0));

    // Posições dos quatro pés
    double dx = table_width / 2.0 - 15.0;
    double dz = table_depth / 2.0 - 15.0;

    std::vector<cg::Vec3> leg_positions = {{-dx, 0, -dz}, {dx, 0, -dz}, {-dx, 0, dz}, {dx, 0, dz}};

    std::vector<std::shared_ptr<cg::Shape>> transformed_legs;

    for (const auto& offset : leg_positions) {
        cg::Mat4 leg_model =
            cg::Mat4::translation(table_position.x + offset.x, 0, table_position.z + offset.z);

        transformed_legs.push_back(table_leg->transformed(leg_model));
    }

    addChair(world, {370, 0, 475});
    addChair(world, {370, 0, 625});
    addChair(world, {370, 0, 550});
    addChair(world, {630, 0, 475});
    addChair(world, {630, 0, 550});
    addChair(world, {630, 0, 625});

    // Luzes
    std::vector<cg::Vec3> light_positions = {{250, 370, 300}, {750, 370, 300}, {500, 370, 750}};
    for (const auto& position : light_positions) {
        auto light = std::make_shared<cg::Light>(position, cg::Vec3{0.65, 0.65, 0.65});
        world.addLight(light);
    }
    world.setAmbientLight({0.3, 0.3, 0.3});

    // Montagem do mundo
    world.addObject(plane_x);
    world.addObject(plane_x2);
    world.addObject(plane_y);
    world.addObject(plane_y2);
    world.addObject(plane_z);
    world.addObject(plane_z2);
    world.addObject(transformed_box1);
    world.addObject(transformed_box2);
    world.addObject(transformed_side_box1);
    world.addObject(transformed_side_box2);
    world.addObject(transformed_table_top);
    for (const auto& leg : transformed_legs) {
        world.addObject(leg);
    }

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
