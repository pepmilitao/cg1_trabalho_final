#pragma once

#include "general_utils/vec3.hpp"

#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/box.hpp"
#include "shapes/cilinder.hpp"
#include "shapes/sphere.hpp"

#include <memory>

namespace cg {

class Pool {
  private:
    World& world;

    void addBox(Vec3 center, double width, double height, double depth,
                SurfaceProperties material) {
        auto box = std::make_shared<Box>(width, height, depth);
        box->setCenter(center);
        box->setColor(material);
        world.addObject(box);
    }

    void addCylinder(Vec3 base, double radius, double height, SurfaceProperties material) {
        auto cylinder = std::make_shared<Cilinder>();
        cylinder->setCenterBase(base);
        cylinder->setCenterTop(base + Vec3{0, height, 0});
        cylinder->setRadius(radius);
        cylinder->setHeight(height);
        cylinder->setDirection({0, 1, 0});
        cylinder->setIsBase(true);
        cylinder->setIsTop(true);
        cylinder->setColor(material);
        world.addObject(cylinder);
    }

  public:
    explicit Pool(World& world) : world(world) {
        // Dimensões (cm)
        const double width = 180.0;
        const double depth = 100.0;
        const double height = 75.0;

        const double border = 8.0;
        const double top_height = 5.0;

        // Centro da mesa: mantém toda a estrutura em X >= 0 e Z >= 0
        const double wall_distance = 100.0;

        const Vec3 center{wall_distance + width / 2.0 + border + 10.0, 0,
                          wall_distance + depth / 2.0 + border + 10.0};

        // Materiais

        SurfaceProperties wood({0.65, 0.25, 0.04}, {0.7, 0.55, 0.35}, {0.30, 0.08, 0.01}, 25.0);

        SurfaceProperties felt({0.02, 0.65, 0.12}, {0.3, 0.4, 0.3}, {0.01, 0.25, 0.03}, 15.0);

        SurfaceProperties black({0.015, 0.015, 0.025}, {0.5, 0.5, 0.6}, {0.01, 0.01, 0.02}, 20.0);

        SurfaceProperties floor_material({0.35, 0.40, 0.55}, {0.4, 0.4, 0.5}, {0.12, 0.14, 0.22},
                                         10.0);

        // Chão (plano XZ)
        auto floor = std::make_shared<Plane>();
        floor->setNormal({0, 1, 0});
        floor->setKnownPoint({0, 0, 0});
        floor->setColor(floor_material);
        world.addObject(floor);

        // Parede XY (fundo)
        auto paredexy = std::make_shared<Plane>();
        paredexy->setNormal({0, 0, 1});
        paredexy->setKnownPoint({0, 0, 0});
        paredexy->setColor(floor_material);
        world.addObject(paredexy);

        // Parede YZ (lateral)
        auto paredeyz = std::make_shared<Plane>();
        paredeyz->setNormal({1, 0, 0});
        paredeyz->setKnownPoint({0, 0, 0});
        paredeyz->setColor(floor_material);
        world.addObject(paredeyz);

        // Pés
        const double leg_radius = 15.0;
        const double leg_height = height - top_height;

        for (double x : {-width / 2.0 + 18.0, width / 2.0 - 18.0}) {
            for (double z : {-depth / 2.0 + 18.0, depth / 2.0 - 18.0}) {
                addCylinder(center + Vec3{x, 0, z}, leg_radius, leg_height, wood);
            }
        }

        // Estrutura de madeira
        const double frame_y = height - top_height / 2.0;

        // Laterais maiores
        for (double z : {-depth / 2.0 - border / 2.0, depth / 2.0 + border / 2.0}) {
            addBox(center + Vec3{0, frame_y, z}, width + 2.0 * border, top_height + 10, border,
                   wood);
        }

        // Laterais menores
        for (double x : {-width / 2.0 - border / 2.0, width / 2.0 + border / 2.0}) {
            addBox(center + Vec3{x, frame_y, 0}, border, top_height + 10, depth, wood);
        }

        // Pano verde
        addBox(center + Vec3{0, height - top_height / 2.0, 0}, width, top_height, depth, felt);

        // Caçapas
        const double pocket_radius = 6.0;
        const double pocket_y = height + 0.5;

        for (double x : {-width / 2.0, 0.0, width / 2.0}) {
            for (double z : {-depth / 2.0, depth / 2.0}) {
                auto pocket = std::make_shared<Sphere>();
                pocket->setRadius(pocket_radius);
                pocket->setCenter(center + Vec3{x, pocket_y, z});
                pocket->setColor(black);
                world.addObject(pocket);
            }
        }

        // Luz
        auto light = std::make_shared<Light>(Vec3{center.x, 100, center.z}, Vec3{0.8, 0.8, 0.8});
        light->type = LightType::POINT;

        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};

} // namespace cg
