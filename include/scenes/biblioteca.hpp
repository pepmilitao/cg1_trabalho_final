// #pragma once
//
// #include "general_utils/mat4.hpp"
// #include "general_utils/vec3.hpp"
//
// #include "scene_utils/light.hpp"
// #include "scene_utils/surface_properties.hpp"
// #include "scene_utils/world.hpp"
//
// #include "shapes/box.hpp"
// #include "shapes/cilinder.hpp"
// #include "shapes/plane.hpp"
//
// #include <memory>
// #include <vector>
//
// namespace cg {
//
// class Biblioteca {
//   private:
//     World& world;
//
//     // Materiais
//     const Vec3 k_brown{0.34, 0.18, 0.13};
//     const Vec3 k_dark_brown{0.07, 0.04, 0.03};
//     const Vec3 k_red{0.8, 0.2, 0.2};
//     const Vec3 k_white{0.8, 0.8, 0.8};
//     const Vec3 k_black{0, 0, 0};
//     const Vec3 k_esp_paredes{0.03, 0.03, 0.03};
//
//     const double alpha_paredes = 1.0;
//
//     void addChair(const Vec3& position) {
//         double width = 45.0;
//         double depth = 45.0;
//         double seat_height = 45.0;
//         double seat_thickness = 5.0;
//         double backrest_height = 45.0;
//         double backrest_thickness = 5.0;
//         double leg_radius = 2.5;
//
//         auto wood = SurfaceProperties(k_brown, k_white, k_dark_brown, 15.0);
//
//         // Assento
//         auto seat = std::make_shared<Box>(width, seat_thickness, depth);
//         seat->setColor(wood);
//
//         auto seat_model = Mat4::translation(position.x, position.y + seat_height, position.z);
//
//         world.addObject(seat->transformed(seat_model));
//
//         // Encosto
//         auto backrest = std::make_shared<Box>(width, backrest_height, backrest_thickness);
//         backrest->setColor(wood);
//
//         auto backrest_model =
//             Mat4::translation(position.x, position.y + seat_height + backrest_height / 2.0,
//                               position.z - depth / 2.0 + backrest_thickness / 2.0);
//
//         world.addObject(backrest->transformed(backrest_model));
//
//         // Pernas
//         double leg_height = seat_height - seat_thickness / 2.0;
//         double leg_offset_x = width / 2.0 - leg_radius;
//         double leg_offset_z = depth / 2.0 - leg_radius;
//
//         auto leg = std::make_shared<Cilinder>();
//         leg->setRadius(leg_radius);
//         leg->setHeight(leg_height);
//         leg->setDirection({0, 1, 0});
//         leg->setCenterBase({0, -leg_height / 2.0, 0});
//         leg->setCenterTop({0, leg_height / 2.0, 0});
//         leg->setColor(wood);
//
//         std::vector<Vec3> leg_positions = {{-leg_offset_x, 0, -leg_offset_z},
//                                            {leg_offset_x, 0, -leg_offset_z},
//                                            {-leg_offset_x, 0, leg_offset_z},
//                                            {leg_offset_x, 0, leg_offset_z}};
//
//         for (const auto& offset : leg_positions) {
//             auto model = Mat4::translation(position.x + offset.x, position.y + leg_height / 2.0,
//                                            position.z + offset.z);
//
//             world.addObject(leg->transformed(model));
//         }
//     }
//
//     void addWalls() {
//         // Parede esquerda
//         auto plane_x = std::make_shared<Plane>();
//         plane_x->setKnownPoint({0, 0, 0});
//         plane_x->setNormal({1, 0, 0});
//         plane_x->setColor(SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));
//         world.addObject(plane_x);
//
//         // Parede direita
//         auto plane_x2 = std::make_shared<Plane>();
//         plane_x2->setKnownPoint({1000, 0, 0});
//         plane_x2->setNormal({-1, 0, 0});
//         plane_x2->setColor(SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));
//         world.addObject(plane_x2);
//
//         // Chão
//         auto plane_y = std::make_shared<Plane>();
//         plane_y->setKnownPoint({0, 0, 0});
//         plane_y->setNormal({0, 1, 0});
//         plane_y->setColor(SurfaceProperties(k_dark_brown, k_black, k_dark_brown, alpha_paredes));
//         world.addObject(plane_y);
//
//         // Teto
//         auto plane_y2 = std::make_shared<Plane>();
//         plane_y2->setKnownPoint({0, 400, 0});
//         plane_y2->setNormal({0, -1, 0});
//         plane_y2->setColor(SurfaceProperties(k_white, k_esp_paredes, k_white, alpha_paredes));
//         world.addObject(plane_y2);
//
//         // Parede frontal
//         auto plane_z = std::make_shared<Plane>();
//         plane_z->setKnownPoint({0, 0, 0});
//         plane_z->setNormal({0, 0, 1});
//         plane_z->setColor(SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));
//         world.addObject(plane_z);
//
//         // Parede traseira
//         auto plane_z2 = std::make_shared<Plane>();
//         plane_z2->setKnownPoint({0, 0, 1000});
//         plane_z2->setNormal({0, 0, -1});
//         plane_z2->setColor(SurfaceProperties(k_brown, k_esp_paredes, k_brown, alpha_paredes));
//         world.addObject(plane_z2);
//     }
//
//     void addShelves() {
//         // Estantes do fundo
//         auto box = std::make_shared<Box>(300.0, 300.0, 60.0);
//         box->setColor(SurfaceProperties(k_red, k_white, k_red, 20.0));
//
//         Mat4 model = Mat4::translation(155, 150, 35);
//         world.addObject(box->transformed(model));
//
//         model = Mat4::translation(690, 0, 0) * model;
//         world.addObject(box->transformed(model));
//
//         // Estantes laterais
//         auto side_shelf = std::make_shared<Box>(60.0, 300.0, 300.0);
//         side_shelf->setColor(SurfaceProperties(k_red, k_white, k_red, 20.0));
//
//         model = Mat4::translation(35, 150, 500);
//         world.addObject(side_shelf->transformed(model));
//
//         model = Mat4::translation(965, 150, 500);
//         world.addObject(side_shelf->transformed(model));
//     }
//
//     void addTable() {
//         double table_width = 180.0;
//         double table_depth = 300.0;
//         double table_height = 75.0;
//
//         double leg_radius = 5.0;
//         double top_height = 10.0;
//
//         Vec3 table_position{500, 0, 550};
//
//         auto table_material = SurfaceProperties(k_brown, k_white, k_dark_brown, 20.0);
//
//         // Tampo
//         auto table_top = std::make_shared<Box>(table_width, top_height, table_depth);
//         table_top->setColor(table_material);
//
//         Mat4 model = Mat4::translation(
//             table_position.x, table_position.y + table_height - top_height / 2.0,
//             table_position.z);
//
//         world.addObject(table_top->transformed(model));
//
//         // Pés
//         auto table_leg = std::make_shared<Cilinder>();
//         table_leg->setRadius(leg_radius);
//         table_leg->setHeight(table_height - top_height);
//         table_leg->setDirection({0, 1, 0});
//         table_leg->setColor(SurfaceProperties(k_dark_brown, k_white, k_dark_brown, 15.0));
//
//         double dx = table_width / 2.0 - 15.0;
//         double dz = table_depth / 2.0 - 15.0;
//
//         std::vector<Vec3> leg_positions = {{-dx, 0, -dz}, {dx, 0, -dz}, {-dx, 0, dz}, {dx, 0,
//         dz}};
//
//         for (const auto& offset : leg_positions) {
//             Mat4 leg_model =
//                 Mat4::translation(table_position.x + offset.x, 0, table_position.z + offset.z);
//
//             world.addObject(table_leg->transformed(leg_model));
//         }
//     }
//
//     void addChairs() {
//         addChair({370, 0, 475});
//         addChair({370, 0, 625});
//         addChair({370, 0, 550});
//
//         addChair({630, 0, 475});
//         addChair({630, 0, 550});
//         addChair({630, 0, 625});
//     }
//
//     void addLights() {
//         std::vector<Vec3> light_positions = {{250, 370, 300}, {750, 370, 300}, {500, 370, 750}};
//
//         for (const auto& position : light_positions) {
//             world.addLight(std::make_shared<Light>(position, Vec3{0.65, 0.65, 0.65}));
//         }
//
//         world.setAmbientLight({0.3, 0.3, 0.3});
//     }
//
//   public:
//     explicit Biblioteca(World& world) : world(world) {
//         addWalls();
//         addShelves();
//         addTable();
//         addChairs();
//         addLights();
//     }
// };
//
// } // namespace cg
