#pragma once

#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"

#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/box.hpp"
#include "shapes/cilinder.hpp"
#include "shapes/cone.hpp"
#include "shapes/group.hpp"
#include "shapes/sphere.hpp"

#include <array>
#include <memory>

namespace cg {

class Pool {
  private:
    World& world;

    void addBox(Vec3 center, double width, double height, double depth,
                SurfaceProperties material, double tile_size = 0.0) {
        auto box = std::make_shared<Box>(width, height, depth);
        box->setCenter(center);
        box->setTileSize(tile_size);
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
    explicit Pool(World& world, std::shared_ptr<Texture> wood_texture = nullptr)
        : world(world) {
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
        wood.texture = wood_texture;

        SurfaceProperties felt({0.02, 0.65, 0.12}, {0.3, 0.4, 0.3}, {0.01, 0.25, 0.03}, 15.0);

        SurfaceProperties hole({0.015, 0.015, 0.025}, {0.0, 0.0, 0.0}, {0.01, 0.01, 0.02}, 20.0);

        SurfaceProperties floor_material({0.35, 0.40, 0.55}, {0.4, 0.4, 0.5}, {0.12, 0.14, 0.22},
                                         10.0);

        SurfaceProperties glass_material({0.7, 0.85, 0.9}, {0.9, 0.9, 0.9}, {0.5, 0.6, 0.65}, 50.0);

        SurfaceProperties chalk_material({0.05, 0.15, 0.8}, {0.4, 0.4, 0.4}, {0.02, 0.05, 0.2}, 40);

        // Bolas de sinuca
        std::array<SurfaceProperties, 9> bolas = {
            SurfaceProperties({0.95, 0.75, 0.02}, {0.9, 0.85, 0.6}, {0.35, 0.25, 0.01}, 80.0),
            SurfaceProperties({0.04, 0.15, 0.75}, {0.7, 0.75, 0.95}, {0.01, 0.03, 0.30}, 80.0),
            SurfaceProperties({0.80, 0.025, 0.035}, {0.9, 0.7, 0.7}, {0.30, 0.01, 0.01}, 80.0),
            SurfaceProperties({0.35, 0.04, 0.55}, {0.8, 0.7, 0.9}, {0.12, 0.01, 0.20}, 80.0),
            SurfaceProperties({0.95, 0.30, 0.015}, {0.9, 0.75, 0.55}, {0.30, 0.08, 0.005}, 80.0),
            SurfaceProperties({0.02, 0.45, 0.12}, {0.7, 0.85, 0.7}, {0.005, 0.15, 0.02}, 80.0),
            SurfaceProperties({0.30, 0.09, 0.025}, {0.7, 0.55, 0.4}, {0.10, 0.025, 0.005}, 80.0),
            SurfaceProperties({0.015, 0.015, 0.02}, {0.65, 0.65, 0.7}, {0.005, 0.005, 0.01}, 80.0),
            SurfaceProperties({0.95, 0.95, 0.90}, {0.9, 0.9, 0.9}, {0.35, 0.35, 0.32}, 80.0),
        };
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
            addBox(center + Vec3{0, frame_y, z}, width + 2.0 * border, frame_height, border, wood, 60);
        }

        // Laterais menores
        for (double x : {-width / 2.0 - border / 2.0, width / 2.0 + border / 2.0}) {
            addBox(center + Vec3{x, frame_y, 0}, border, frame_height, depth, wood, 60);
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
                pocket->setColor(hole);
                world.addObject(pocket);
            }
        }

        // Bolas
        const double ball_radius = 2.85;
        const double ball_spacing = 0.1;
        const double ball_diameter = 2.0 * ball_radius + ball_spacing;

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

                ball->setColor(bolas[(row + col) % 8]);
                world.addObject(ball);
            }
        }

        // Bola branca
        auto ball = std::make_shared<Sphere>();
        ball->setRadius(ball_radius);
        ball->setCenter({center.x - width / 2.0 + 50.0, height + ball_radius, center.z});
        ball->setColor(bolas[8]);
        world.addObject(ball);

        // Taco de sinuca
        auto taco = std::make_shared<Cilinder>();

        const double taco_length = 145.0;
        const double taco_radius = 1.0;
        const double angle = 10.0 * M_PI / 180.0;

        Vec3 direction{-1, sin(angle), 0};

        Vec3 base{center.x - width / 2.0 + 40.0, height + ball_radius, center.z};

        taco->setRadius(taco_radius);
        taco->setHeight(taco_length);
        taco->setDirection(direction.norm());

        taco->setCenterBase(base);
        taco->setCenterTop(base + direction.norm() * taco_length);

        taco->setIsBase(true);
        taco->setIsTop(true);
        taco->setColor(wood);

        world.addObject(taco);

        //// Taça ////

        auto glass = std::make_shared<Group>();
        glass->setColor(glass_material);

        // Posição sobre a borda direita da mesa
        Vec3 glass_position{center.x, height + frame_height / 2.0,
                            center.z - depth / 2.0 - border / 2.0};

        // Base
        auto glass_base = std::make_shared<Cilinder>();
        glass_base->setCenterBase(glass_position);
        glass_base->setCenterTop(glass_position + Vec3{0, 1.5, 0});
        glass_base->setRadius(4);
        glass_base->setHeight(1.5);
        glass_base->setDirection({0, 1, 0});
        glass_base->setIsBase(true);
        glass_base->setIsTop(true);
        glass_base->setColor(glass_material);

        glass->addObject(glass_base);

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

        glass->addObject(glass_stem);

        // Bojo
        auto glass_bowl = std::make_shared<Cone>();
        glass_bowl->setCenterBase(glass_position + Vec3{0, 15, 0});
        glass_bowl->setVertice(glass_position + Vec3{0, 6, 0});
        glass_bowl->setDirection({0, -1, 0});
        glass_bowl->setRadius(5);
        glass_bowl->setHeight(9);
        glass_bowl->setIsBase(true);
        glass_bowl->setColor(glass_material);

        glass->addObject(glass_bowl);

        world.addObject(glass);

        // Giz de sinuca
        const double chalk_size = 2.5;

        auto chalk = std::make_shared<Box>(chalk_size, chalk_size, chalk_size);
        chalk->setColor(chalk_material);

        Vec3 chalk_position{center.x + width / 2.0 + border / 2.0,
                            height + top_height + chalk_size / 2.0, center.z + 15.0};

        world.addObject(chalk->transformed(
            Mat4::translation(chalk_position.x, chalk_position.y, chalk_position.z)));

        auto light = std::make_shared<Light>(Vec3{center.x, 180, center.z}, Vec3{0.8, 0.8, 0.8});
        light->type = LightType::POINT;

        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};
} // namespace cg
