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
        // Dimensões (cm) — mesa de 7 pés
        const double width = 280.0; // Área útil no eixo X
        const double depth = 150.0; // Área útil no eixo Z
        const double height = 80.0; // Altura da superfície de jogo

        const double border = 13.0;
        const double top_height = 5.0;

        // Distância das paredes
        const double wall_distance = 200.0;
        const double margin = 10.0;

        // Dimensões externas: 224 x 125 cm
        const Vec3 center{wall_distance + width / 2.0 + border + margin, 0,
                          wall_distance + depth / 2.0 + border + margin};

        // Materiais

        SurfaceProperties wood({0.65, 0.25, 0.04}, {0.7, 0.55, 0.35}, {0.30, 0.08, 0.01}, 25.0);

        SurfaceProperties felt({0.02, 0.65, 0.12}, {0.3, 0.4, 0.3}, {0.01, 0.25, 0.03}, 15.0);

        SurfaceProperties black({0.015, 0.015, 0.025}, {0.0, 0.0, 0.0}, {0.01, 0.01, 0.02}, 20.0);

        SurfaceProperties floor_material({0.35, 0.40, 0.55}, {0.4, 0.4, 0.5}, {0.12, 0.14, 0.22},
                                         10.0);

        // Chão (plano XZ)
        auto floor = std::make_shared<Plane>();
        floor->setNormal({0, 1, 0});
        floor->setKnownPoint({0, 0, 0});
        floor->setColor(floor_material);
        world.addObject(floor);

        const double leg_radius = 6.0;
        const double leg_height = height - top_height;

        for (double x : {-width / 2.0 + 30.0, width / 2.0 - 30.0}) {
            for (double z : {-depth / 2.0 + 25.0, depth / 2.0 - 25.0}) {
                addCylinder(center + Vec3{x, 0, z}, leg_radius, leg_height, wood);
            }
        }

        // Estrutura de madeira
        const double frame_height = 10.0;
        const double frame_y = height - top_height + frame_height / 2.0;

        // Laterais maiores
        for (double z : {-depth / 2.0 - border / 2.0, depth / 2.0 + border / 2.0}) {
            addBox(center + Vec3{0, frame_y, z}, width + 2.0 * border, frame_height, border, wood);
        }

        // Laterais menores
        for (double x : {-width / 2.0 - border / 2.0, width / 2.0 + border / 2.0}) {
            addBox(center + Vec3{x, frame_y, 0}, border, frame_height, depth, wood);
        }

        // Pano verde
        addBox(center + Vec3{0, height - top_height / 2.0, 0}, width, top_height, depth, felt);

        // Caçapas
        const double pocket_radius = 5.0;
        const double pocket_y = height;

        for (double x : {-width / 2.0, 0.0, width / 2.0}) {
            for (double z : {-depth / 2.0, depth / 2.0}) {
                auto pocket = std::make_shared<Sphere>();
                pocket->setRadius(pocket_radius);
                pocket->setCenter(center + Vec3{x, pocket_y, z});
                pocket->setColor(black);
                world.addObject(pocket);
            }
        }

        // Bolas
        const double ball_radius = 2.85;
        const double ball_spacing = 0.1;
        const double ball_diameter = 2.0 * ball_radius + ball_spacing;
        SurfaceProperties ball_material({0.85, 0.015, 0.02}, {0.9, 0.9, 0.9}, {0.35, 0.005, 0.005},
                                        80.0);

        const double start_x = center.x + width / 2.0 - 50.0;
        const double start_z = center.z;

        // Triângulo com a base paralela ao lado menor da mesa
        for (int row = 0; row < 5; row++) {
            for (int col = 0; col <= row; col++) {
                auto ball = std::make_shared<Sphere>();

                ball->setRadius(ball_radius);

                // Fileiras crescem em direção ao centro da mesa (eixo X)
                double x = start_x + row * ball_diameter * std::sqrt(3.0) / 2.0;

                // Bolas de cada fileira são distribuídas no eixo Z
                double z = start_z + (col - row / 2.0) * ball_diameter;

                ball->setCenter({x, height + ball_radius, z});

                ball->setColor(ball_material);
                world.addObject(ball);
            }
        }
        // Bola branca
        auto ball = std::make_shared<Sphere>();
        ball->setRadius(ball_radius);
        ball->setCenter({center.x - width / 2.0 + 50.0, height + ball_radius, center.z});
        ball->setColor(ball_material);
        world.addObject(ball);

        // Luz
        auto light = std::make_shared<Light>(Vec3{center.x, 180, center.z}, Vec3{0.8, 0.8, 0.8});
        light->type = LightType::POINT;

        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};

} // namespace cg
