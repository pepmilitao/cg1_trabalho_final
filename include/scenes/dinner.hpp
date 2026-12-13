
#pragma once

#include "general_utils/vec3.hpp"

#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/cilinder.hpp"
#include "shapes/cone.hpp"
#include "shapes/plane.hpp"
#include "shapes/sphere.hpp"
#include "shapes/triangle.hpp"

#include <memory>

namespace cg {

class Dinner {
  private:
    void addCard(World& world, Vec3 center, double width, double height,
                 SurfaceProperties material) {
        double x = width / 2.0;
        double z = height / 2.0;

        ListMesh mesh;

        mesh.vertices = {center + Vec3{-x, 0, -z}, center + Vec3{x, 0, -z}, center + Vec3{x, 0, z},
                         center + Vec3{-x, 0, z}};
        mesh.faces = {{0, 2, 1}, {0, 3, 2}};

        auto card = std::make_shared<Triangle>();
        card->setListMesh(mesh);
        card->setColor(material);

        world.addObject(card);
    }
    World& world;

  public:
    explicit Dinner(World& world) : world(world) {

        // Chão
        auto chao = std::make_shared<Plane>();
        chao->setNormal({0, 1, 0});
        chao->setKnownPoint({0, 0, 0});
        chao->setColor(SurfaceProperties({0.1, 0.9, 0.1}, {0.5, 0.5, 0.5}, {0.1, 0.9, 0.1}, 10));
        world.addObject(chao);

        // Plano XY (normal ao eixo Z)
        auto plano_xy = std::make_shared<Plane>();
        plano_xy->setNormal({0, 0, 1});
        plano_xy->setKnownPoint({0, 0, 0});
        plano_xy->setColor(
            SurfaceProperties({0.8, 0.2, 0.2}, {0.5, 0.5, 0.5}, {0.4, 0.1, 0.1}, 10));
        // world.addObject(plano_xy);

        // Plano YZ (normal ao eixo X)
        auto plano_yz = std::make_shared<Plane>();
        plano_yz->setNormal({1, 0, 0});
        plano_yz->setKnownPoint({0, 0, 0});
        plano_yz->setColor(
            SurfaceProperties({0.2, 0.2, 0.8}, {0.5, 0.5, 0.5}, {0.1, 0.1, 0.4}, 10));
        // world.addObject(plano_yz);

        // Mesa
        SurfaceProperties madeira({0.6, 0.3, 0.1}, {0.5, 0.5, 0.5}, {0.3, 0.15, 0.05}, 20);

        Vec3 centro{100, 0, 100};

        // Tampo circular
        auto tampo = std::make_shared<Cilinder>();
        tampo->setCenterBase({centro.x, 65, centro.z});
        tampo->setCenterTop({centro.x, 75, centro.z});
        tampo->setRadius(50);
        tampo->setHeight(10);
        tampo->setDirection({0, 1, 0});
        tampo->setIsBase(true);
        tampo->setIsTop(true);
        tampo->setColor(madeira);
        world.addObject(tampo);

        // Pés da mesa
        constexpr double leg_radius = 3.0;
        constexpr double leg_height = 65.0;
        constexpr double leg_offset = 18.0;

        for (double x : {-leg_offset, leg_offset}) {
            for (double z : {-leg_offset, leg_offset}) {
                auto pe = std::make_shared<Cilinder>();

                pe->setCenterBase({centro.x + x, 0, centro.z + z});

                pe->setCenterTop({centro.x + x, leg_height, centro.z + z});

                pe->setRadius(leg_radius);
                pe->setHeight(leg_height);
                pe->setDirection({0, 1, 0});
                pe->setIsBase(true);
                pe->setIsTop(false);
                pe->setColor(madeira);

                world.addObject(pe);
            }
        }

        // Taça
        Vec3 glass_position{centro.x + 30, 75, centro.z};

        SurfaceProperties glass_material({0.7, 0.85, 0.9}, {0.9, 0.9, 0.9}, {0.5, 0.6, 0.65}, 50.0);

        // Base da taça
        auto glass_base = std::make_shared<Cilinder>();
        glass_base->setCenterBase(glass_position);
        glass_base->setCenterTop(glass_position + Vec3{0, 1.5, 0});
        glass_base->setRadius(4);
        glass_base->setHeight(1.5);
        glass_base->setDirection({0, 1, 0});
        glass_base->setIsBase(true);
        glass_base->setIsTop(true);
        glass_base->setColor(glass_material);
        world.addObject(glass_base);

        // Haste
        auto glass_stem = std::make_shared<Cilinder>();
        glass_stem->setCenterBase(glass_position + Vec3{0, 1.5, 0});
        glass_stem->setCenterTop(glass_position + Vec3{0, 9, 0});
        glass_stem->setRadius(0.8);
        glass_stem->setHeight(7.5);
        glass_stem->setDirection({0, 1, 0});
        glass_stem->setIsBase(true);
        glass_stem->setIsTop(true);
        glass_stem->setColor(glass_material);
        world.addObject(glass_stem);

        // Bojo da taça
        auto glass_bowl = std::make_shared<Cone>();

        glass_bowl->setCenterBase(glass_position + Vec3{0, 15, 0});
        glass_bowl->setVertice(glass_position + Vec3{0, 6, 0});
        glass_bowl->setDirection({0, -1, 0});
        glass_bowl->setRadius(5);
        glass_bowl->setHeight(9);
        glass_bowl->setIsBase(false);
        glass_bowl->setColor(glass_material);

        world.addObject(glass_bowl);

        // Copo
        auto cup = std::make_shared<Cilinder>();

        SurfaceProperties cup_material({0.65, 0.8, 0.85}, {0.8, 0.8, 0.8}, {0.4, 0.5, 0.55}, 40.0);

        cup->setCenterBase({centro.x - 35, 75.1, centro.z + 10});
        cup->setCenterTop({centro.x - 15, 86, centro.z + 10});
        cup->setRadius(5);
        cup->setHeight(11);
        cup->setDirection({0, 1, 0});
        cup->setIsBase(true);
        cup->setIsTop(false);
        cup->setColor(cup_material);

        world.addObject(cup);

        SurfaceProperties card_material1({0.9, 0.08, 0.2}, {0.5, 0.5, 0.5}, {0.8, 0.8, 0.8}, 10.0);
        SurfaceProperties card_material2({0.2, 0.08, 0.8}, {0.5, 0.5, 0.5}, {0.8, 0.8, 0.8}, 10.0);

        addCard(world, {centro.x, 75.5, centro.z}, 5.7, 8.9, card_material1);
        addCard(world, {centro.x + 2, 75.6, centro.z}, 5.7, 8.9, card_material2);
        addCard(world, {centro.x + 4, 75.7, centro.z}, 5.7, 8.9, card_material1);
        addCard(world, {centro.x + 6, 75.8, centro.z}, 5.7, 8.9, card_material2);
        addCard(world, {centro.x + 8, 75.9, centro.z}, 5.7, 8.9, card_material1);
        addCard(world, {centro.x + 10, 76, centro.z}, 5.7, 8.9, card_material2);
        addCard(world, {centro.x + 12, 76.1, centro.z}, 5.7, 8.9, card_material1);
        addCard(world, {centro.x + 14, 76.2, centro.z}, 5.7, 8.9, card_material2);

        // Luz
        auto light = std::make_shared<Light>(Vec3{300, 250, 100}, Vec3{0.8, 0.8, 0.8});
        light->type = LightType::POINT;

        world.addLight(light);
        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};

} // namespace cg
