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

    void addBox(Vec3 center, double width, double height, double depth, SurfaceProperties material,
                double tile_size = 0.0) {
        auto box = std::make_shared<Box>(width, height, depth);
        box->setCenter(center);
        box->setTileSize(tile_size);
        box->setColor(material);
        world.addObject(box);
    }

    void addCylinder(Vec3 base, double radius, double height, SurfaceProperties material,
                     const Vec3& dir = {0, 1, 0}) {
        auto cylinder = std::make_shared<Cilinder>(base, radius, height, dir, material);
        world.addObject(cylinder);
    }

  public:
    explicit Pool(World& world, std::shared_ptr<Texture> wood_texture = nullptr) : world(world) {
        // --- Dimensions (cm) ---
        const double width = 280.0; // playing area X
        const double depth = 150.0; // playing area Z
        const double height = 80.0; // felt top (playing surface)

        const double border = 13.0;
        const double top_height = 5.0;    // felt thickness → felt spans [75, 80]
        const double frame_height = 5.0;  // rail above felt → rail spans [80, 85]
        const double apron_height = 12.0; // apron below felt → spans [63, 75]

        const double wall_distance = 200.0;
        const double margin = 10.0;

        const Vec3 center{wall_distance + width / 2.0 + border + margin, 0,
                          wall_distance + depth / 2.0 + border + margin};

        // --- Materials ---
        SurfaceProperties wood({0.65, 0.25, 0.04}, {0.7, 0.55, 0.35}, {0.30, 0.08, 0.01}, 25.0);
        wood.texture = wood_texture;

        SurfaceProperties felt({0.02, 0.65, 0.12}, {0.3, 0.4, 0.3}, {0.01, 0.25, 0.03}, 15.0);
        SurfaceProperties hole({0.015, 0.015, 0.025}, {0.0, 0.0, 0.0}, {0.01, 0.01, 0.02}, 20.0);
        SurfaceProperties floor_material({0.35, 0.40, 0.55}, {0.4, 0.4, 0.5}, {0.12, 0.14, 0.22},
                                         10.0);
        SurfaceProperties glass_material({0.7, 0.85, 0.9}, {0.9, 0.9, 0.9}, {0.5, 0.6, 0.65}, 50.0);
        SurfaceProperties chalk_material({0.05, 0.15, 0.8}, {0.4, 0.4, 0.4}, {0.02, 0.05, 0.2},
                                         40.0);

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

        // --- Floor ---
        auto floor = std::make_shared<Plane>();
        floor->setNormal({0, 1, 0});
        floor->setKnownPoint({0, 0, 0});
        floor->setColor(floor_material);
        world.addObject(floor);

        // --- Legs: floor → felt bottom ---
        const double leg_radius = 6.0;
        const double leg_height = height - top_height; // 75

        for (double x : {-width / 2.0 + 30.0, width / 2.0 - 30.0}) {
            for (double z : {-depth / 2.0 + 25.0, depth / 2.0 - 25.0}) {
                addCylinder(center + Vec3{x, 0, z}, leg_radius, leg_height, wood);
            }
        }

        // --- Apron: below felt, hides underside, connects legs ---
        const double apron_y = height - top_height - apron_height / 2.0; // 69
        addBox(center + Vec3{0, apron_y, 0}, width + 2.0 * border, apron_height,
               depth + 2.0 * border, wood, 60);

        // --- Felt: spans [75, 80] ---
        addBox(center + Vec3{0, height - top_height / 2.0, 0}, width, top_height, depth, felt);

        // --- Rails: on top of felt, span [80, 85] ---
        const double frame_y = height + frame_height / 2.0; // 82.5

        // Long rails (along X)
        for (double z : {-depth / 2.0 - border / 2.0, depth / 2.0 + border / 2.0}) {
            addBox(center + Vec3{0, frame_y, z}, width + 2.0 * border, frame_height, border, wood,
                   60);
        }
        // Short rails (along Z)
        for (double x : {-width / 2.0 - border / 2.0, width / 2.0 + border / 2.0}) {
            addBox(center + Vec3{x, frame_y, 0}, border, frame_height, depth, wood, 60);
        }

        // --- Pockets: spheres sunk so top is flush with felt ---
        const double pocket_radius = 5.0;
        const double pocket_y = height - pocket_radius;

        for (double x : {-width / 2.0, 0.0, width / 2.0}) {
            for (double z : {-depth / 2.0, depth / 2.0}) {
                auto pocket = std::make_shared<Sphere>();
                pocket->setRadius(pocket_radius);
                pocket->setCenter(center + Vec3{x, pocket_y, z});
                pocket->setColor(hole);
                world.addObject(pocket);
            }
        }

        // --- Balls ---
        const double ball_radius = 2.85;
        const double ball_spacing = 0.1;
        const double ball_diameter = 2.0 * ball_radius + ball_spacing;

        // Rack on the RIGHT, triangle pointing LEFT (toward white ball)
        const double rack_start_x = center.x - width / 2.0 + 50.0;
        const double rack_start_z = center.z;

        for (int row = 0; row < 5; row++) {
            for (int col = 0; col <= row; col++) {
                auto ball = std::make_shared<Sphere>();
                ball->setRadius(ball_radius);
                double x = rack_start_x - row * ball_diameter * std::sqrt(3.0) / 2.0;
                double z = rack_start_z + (col - row / 2.0) * ball_diameter;
                ball->setCenter({x, height + ball_radius, z});
                ball->setColor(bolas[(row + col) % 8]);
                world.addObject(ball);
            }
        }

        // White ball on the RIGHT
        const double white_x = center.x + width / 2.0 - 50.0; // 80 from edge for visible cue
        const double white_y = height + ball_radius;
        auto white = std::make_shared<Sphere>();
        white->setRadius(ball_radius);
        white->setCenter({white_x, white_y, center.z});
        white->setColor(bolas[8]);
        world.addObject(white);

        // Cue: butt outside RIGHT edge, tip just right of white ball, pointing LEFT
        const double taco_radius = 1.0;
        const double taco_length = 120.0; // shorter visual cue (80 cm)

        const double cue_tip_x = white_x + ball_radius + 5;
        const Vec3 cue_dir{1, 0.3, 0};
        const Vec3 cue_base{cue_tip_x, white_y, center.z};

        auto taco = std::make_shared<Cilinder>(cue_base, taco_radius, taco_length, cue_dir, wood);
        world.addObject(taco);

        // --- Glass: on rail top ---
        auto glass = std::make_shared<Group>();
        glass->setColor(glass_material);

        const Vec3 glass_position{center.x, height + frame_height,
                                  center.z - depth / 2.0 - border / 2.0};

        // Base
        auto glass_base =
            std::make_shared<Cilinder>(glass_position, 4.0, 1.5, Vec3{0, 1, 0}, glass_material);
        glass->addObject(glass_base);

        // Stem
        auto glass_stem = std::make_shared<Cilinder>(glass_position + Vec3{0, 1.5, 0}, 0.8, 7.5,
                                                     Vec3{0, 1, 0}, glass_material);
        glass->addObject(glass_stem);

        // Base disk = rim (Y = 103), apex = stem top (Y = 94), cone opens upward.
        // direction = base → apex = DOWN (0, -1, 0), height = 9, radius = 5.
        auto glass_bowl = std::make_shared<Cone>(
            glass_position + Vec3{0, 1.5 + 7.5 + 9, 0}, // base center at Y = 103 (rim)
            5.0,                                        // radius at rim
            9.0,                                        // height (base to apex)
            Vec3{0, -1, 0},                             // axis base → apex = DOWN
            glass_material);

        glass->addObject(glass_bowl);

        world.addObject(glass);

        // --- Chalk: on short rail top ---
        const double chalk_size = 2.5;
        auto chalk = std::make_shared<Box>(chalk_size, chalk_size, chalk_size);
        chalk->setColor(chalk_material);

        const Vec3 chalk_position{center.x + width / 2.0 + border / 2.0,
                                  height + frame_height + chalk_size / 2.0, center.z + 15.0};

        world.addObject(chalk->transformed(
            Mat4::translation(chalk_position.x, chalk_position.y, chalk_position.z)));

        // --- Light ---
        auto light = std::make_shared<Light>(Vec3{center.x, 180, center.z}, Vec3{0.8, 0.8, 0.8});
        light->type = LightType::POINT;
        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};
} // namespace cg
