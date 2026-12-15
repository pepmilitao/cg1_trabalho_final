//
// #pragma once
//
// #include "general_utils/vec3.hpp"
//
// #include "scene_utils/light.hpp"
// #include "scene_utils/surface_properties.hpp"
// #include "scene_utils/world.hpp"
//
// #include "shapes/cilinder.hpp"
// #include "shapes/cone.hpp"
// #include "shapes/group.hpp"
// #include "shapes/plane.hpp"
// #include "shapes/triangle.hpp"
//
// #include <memory>
//
// namespace cg {
//
// class Dinner {
//   private:
//     World& world;
//
//     void addCard(Group& group, Vec3 center, double width, double height,
//                  SurfaceProperties material) {
//         double x = width / 2.0;
//         double z = height / 2.0;
//
//         ListMesh mesh;
//
//         mesh.vertices = {center + Vec3{-x, 0, -z}, center + Vec3{x, 0, -z}, center + Vec3{x, 0,
//         z},
//                          center + Vec3{-x, 0, z}};
//
//         mesh.faces = {{0, 2, 1}, {0, 3, 2}};
//
//         auto card = std::make_shared<Triangle>();
//         card->setListMesh(mesh);
//         card->setColor(material);
//
//         group.addObject(card);
//     }
//
//   public:
//     explicit Dinner(World& world) : world(world) {
//
//         // Chão
//         auto chao = std::make_shared<Plane>();
//         chao->setNormal({0, 1, 0});
//         chao->setKnownPoint({0, 0, 0});
//         chao->setColor(SurfaceProperties({0.1, 0.9, 0.1}, {0.5, 0.5, 0.5}, {0.1, 0.9, 0.1}, 10));
//
//         world.addObject(chao);
//
//         // Materiais
//         SurfaceProperties madeira({0.6, 0.3, 0.1}, {0.5, 0.5, 0.5}, {0.3, 0.15, 0.05}, 20);
//
//         SurfaceProperties glass_material({0.7, 0.85, 0.9}, {0.9, 0.9, 0.9}, {0.5, 0.6,
//         0.65}, 50.0);
//
//         SurfaceProperties cup_material({0.65, 0.8, 0.85}, {0.8, 0.8, 0.8}, {0.4, 0.5,
//         0.55}, 40.0);
//
//         SurfaceProperties card_material1({0.9, 0.08, 0.2}, {0.5, 0.5, 0.5}, {0.8, 0.8,
//         0.8}, 10.0);
//
//         SurfaceProperties card_material2({0.2, 0.08, 0.8}, {0.5, 0.5, 0.5}, {0.8, 0.8,
//         0.8}, 10.0);
//
//         Vec3 centro{100, 0, 100};
//
//         //// Mesa ////
//
//         auto table = std::make_shared<Group>();
//         table->setColor(madeira);
//
//         // Tampo circular
//         auto tampo = std::make_shared<Cilinder>();
//         tampo->setCenterBase({centro.x, 65, centro.z});
//         tampo->setCenterTop({centro.x, 75, centro.z});
//         tampo->setRadius(50);
//         tampo->setHeight(10);
//         tampo->setDirection({0, 1, 0});
//         tampo->setIsBase(true);
//         tampo->setIsTop(true);
//         tampo->setColor(madeira);
//
//         table->addObject(tampo);
//
//         // Pés da mesa
//         constexpr double leg_radius = 3.0;
//         constexpr double leg_height = 65.0;
//         constexpr double leg_offset = 18.0;
//
//         for (double x : {-leg_offset, leg_offset}) {
//             for (double z : {-leg_offset, leg_offset}) {
//                 auto pe = std::make_shared<Cilinder>();
//
//                 pe->setCenterBase({centro.x + x, 0, centro.z + z});
//
//                 pe->setCenterTop({centro.x + x, leg_height, centro.z + z});
//
//                 pe->setRadius(leg_radius);
//                 pe->setHeight(leg_height);
//                 pe->setDirection({0, 1, 0});
//                 pe->setIsBase(true);
//                 pe->setIsTop(false);
//                 pe->setColor(madeira);
//
//                 table->addObject(pe);
//             }
//         }
//
//         world.addObject(table);
//
//         //// Taça ////
//
//         auto glass = std::make_shared<Group>();
//         glass->setColor(glass_material);
//
//         Vec3 glass_position{centro.x + 30, 75, centro.z};
//
//         // Base
//         auto glass_base = std::make_shared<Cilinder>();
//         glass_base->setCenterBase(glass_position);
//         glass_base->setCenterTop(glass_position + Vec3{0, 1.5, 0});
//         glass_base->setRadius(4);
//         glass_base->setHeight(1.5);
//         glass_base->setDirection({0, 1, 0});
//         glass_base->setIsBase(true);
//         glass_base->setIsTop(true);
//         glass_base->setColor(glass_material);
//
//         glass->addObject(glass_base);
//
//         // Haste
//         auto glass_stem = std::make_shared<Cilinder>();
//         glass_stem->setCenterBase(glass_position + Vec3{0, 1.5, 0});
//         glass_stem->setCenterTop(glass_position + Vec3{0, 9, 0});
//         glass_stem->setRadius(0.8);
//         glass_stem->setHeight(7.5);
//         glass_stem->setDirection({0, 1, 0});
//         glass_stem->setIsBase(true);
//         glass_stem->setIsTop(true);
//         glass_stem->setColor(glass_material);
//
//         glass->addObject(glass_stem);
//
//         // Bojo
//         auto glass_bowl = std::make_shared<Cone>();
//         glass_bowl->setCenterBase(glass_position + Vec3{0, 15, 0});
//         glass_bowl->setVertice(glass_position + Vec3{0, 6, 0});
//         glass_bowl->setDirection({0, -1, 0});
//         glass_bowl->setRadius(5);
//         glass_bowl->setHeight(9);
//         glass_bowl->setIsBase(false);
//         glass_bowl->setColor(glass_material);
//
//         glass->addObject(glass_bowl);
//
//         world.addObject(glass);
//
//         //// Copo ////
//
//         auto cup_group = std::make_shared<Group>();
//         cup_group->setColor(cup_material);
//
//         auto cup = std::make_shared<Cilinder>();
//
//         cup->setCenterBase({centro.x - 35, 75.1, centro.z + 10});
//         cup->setCenterTop({centro.x - 15, 86, centro.z + 10});
//         cup->setRadius(5);
//         cup->setHeight(11);
//         cup->setDirection({0, 1, 0});
//         cup->setIsBase(true);
//         cup->setIsTop(false);
//         cup->setColor(cup_material);
//
//         cup_group->addObject(cup);
//
//         world.addObject(cup_group);
//
//         //// Cartas ////
//
//         auto red_cards = std::make_shared<Group>();
//         red_cards->setColor(card_material1);
//
//         auto blue_cards = std::make_shared<Group>();
//         blue_cards->setColor(card_material2);
//
//         addCard(*red_cards, {centro.x, 75.5, centro.z}, 5.7, 8.9, card_material1);
//
//         addCard(*blue_cards, {centro.x + 2, 75.6, centro.z}, 5.7, 8.9, card_material2);
//
//         addCard(*red_cards, {centro.x + 4, 75.7, centro.z}, 5.7, 8.9, card_material1);
//
//         addCard(*blue_cards, {centro.x + 6, 75.8, centro.z}, 5.7, 8.9, card_material2);
//
//         addCard(*red_cards, {centro.x + 8, 75.9, centro.z}, 5.7, 8.9, card_material1);
//
//         addCard(*blue_cards, {centro.x + 10, 76, centro.z}, 5.7, 8.9, card_material2);
//
//         addCard(*red_cards, {centro.x + 12, 76.1, centro.z}, 5.7, 8.9, card_material1);
//
//         addCard(*blue_cards, {centro.x + 14, 76.2, centro.z}, 5.7, 8.9, card_material2);
//
//         world.addObject(red_cards);
//         world.addObject(blue_cards);
//
//         //// Luz ////
//
//         auto light = std::make_shared<Light>(Vec3{300, 250, 100}, Vec3{0.8, 0.8, 0.8});
//
//         light->type = LightType::POINT;
//
//         world.addLight(light);
//         world.setAmbientLight({0.15, 0.15, 0.15});
//     }
// };
//
// } // namespace cg
