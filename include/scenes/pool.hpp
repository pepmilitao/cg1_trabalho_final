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

    // Adiciona o objeto ao grupo, se um grupo for passado, ou ao mundo
    void addTo(const std::shared_ptr<Shape>& object, const std::shared_ptr<Group>& group) {
        if (group)
            group->addObject(object);
        else
            world.addObject(object);
    }

    void addBox(Vec3 center, double width, double height, double depth, SurfaceProperties material,
                double tile_size = 0.0, const std::shared_ptr<Group>& group = nullptr) {
        auto box = std::make_shared<Box>(width, height, depth);
        box->setCenter(center);
        box->setTileSize(tile_size);
        box->setColor(material);
        addTo(box, group);
    }

    void addCylinder(Vec3 base, double radius, double height, SurfaceProperties material,
                     const Vec3& dir = {0, 1, 0}, double tile_size = 0.0, 
                     const std::shared_ptr<Group>& group = nullptr) {
        auto cylinder = std::make_shared<Cilinder>(base, radius, height, dir, material);
        cylinder->setTileSize(tile_size);
        addTo(cylinder, group);
    }

  public:
    explicit Pool(World& world, std::shared_ptr<Texture> wood_texture = nullptr) : world(world) {
        // ==================== DIMENSIONS ====================
        const double width = 280.0;
        const double depth = 150.0;
        const double height = 80.0;

        const double border = 13.0;
        const double top_height = 5.0;
        const double frame_height = 5.0;
        const double apron_height = 12.0;

        const double wall_distance = 200.0;
        const double margin = 10.0;

        const Vec3 center{wall_distance + width / 2.0 + border + margin, 0,
                          wall_distance + depth / 2.0 + border + margin};

        // ==================== MATERIALS ====================
        SurfaceProperties wood({0.28, 0.11, 0.045}, {0.16, 0.10, 0.07}, {0.28, 0.11, 0.045}, 45.0);
        wood.texture = wood_texture;

        SurfaceProperties felt({0.018, 0.20, 0.075}, {0.03, 0.05, 0.03}, {0.018, 0.20, 0.075}, 6.0);
        SurfaceProperties hole({0.012, 0.010, 0.012}, {0.005, 0.005, 0.005}, {0.012, 0.010, 0.012},
                               2.0);
        SurfaceProperties floor_material({0.32, 0.24, 0.17}, {0.09, 0.07, 0.05}, {0.32, 0.24, 0.17},
                                         20.0);
        SurfaceProperties wall_material({0.18, 0.14, 0.10}, {0.03, 0.02, 0.02}, {0.18, 0.14, 0.10},
                                        8.0);
        SurfaceProperties ceiling_material({0.12, 0.12, 0.13}, {0.02, 0.02, 0.02},
                                           {0.12, 0.12, 0.13}, 5.0);
        SurfaceProperties rug_material({0.35, 0.08, 0.06}, {0.02, 0.02, 0.02}, {0.35, 0.08, 0.06},
                                       3.0);
        SurfaceProperties glass_material({0.92, 0.95, 0.97}, {0.95, 0.95, 0.95}, {0.92, 0.95, 0.97},
                                         250.0);
        SurfaceProperties chalk_material({0.035, 0.14, 0.52}, {0.03, 0.04, 0.06},
                                         {0.035, 0.14, 0.52}, 8.0);
        SurfaceProperties line_material({0.90, 0.88, 0.80}, {0.10, 0.10, 0.10}, {0.90, 0.88, 0.80},
                                        5.0);
        SurfaceProperties shade_material({0.15, 0.12, 0.08}, {0.20, 0.18, 0.12}, {0.15, 0.12, 0.08},
                                         20.0);
        SurfaceProperties window_material({0.90, 0.95, 1.00}, {0.00, 0.00, 0.00},
                                          {0.90, 0.95, 1.00}, 1.0);
        SurfaceProperties pocket_rim_material({0.20, 0.10, 0.04}, {0.10, 0.08, 0.05},
                                              {0.20, 0.10, 0.04}, 30.0);
        SurfaceProperties white_ball_material({0.92, 0.92, 0.88}, {0.88, 0.88, 0.88},
                                              {0.92, 0.92, 0.88}, 160.0);
        SurfaceProperties cue_wood({0.58, 0.38, 0.14}, {0.35, 0.28, 0.16}, {0.58, 0.38, 0.14},
                                   55.0);
        SurfaceProperties cue_wrap({0.08, 0.05, 0.03}, {0.15, 0.12, 0.08}, {0.08, 0.05, 0.03},
                                   25.0);
        SurfaceProperties rack_wood({0.22, 0.09, 0.035}, {0.14, 0.09, 0.06}, {0.22, 0.09, 0.035},
                                    40.0);
        SurfaceProperties slate_material({0.04, 0.04, 0.05}, {0.15, 0.15, 0.15}, {0.04, 0.04, 0.05},
                                         30.0);
        SurfaceProperties bead_rail_mat({0.35, 0.25, 0.12}, {0.25, 0.20, 0.12}, {0.35, 0.25, 0.12},
                                        40.0);
        SurfaceProperties bead_p1_mat({0.85, 0.15, 0.10}, {0.6, 0.5, 0.4}, {0.85, 0.15, 0.10},
                                      80.0);
        SurfaceProperties bead_p2_mat({0.10, 0.25, 0.85}, {0.6, 0.5, 0.4}, {0.10, 0.25, 0.85},
                                      80.0);

        std::array<SurfaceProperties, 9> bolas = {
            SurfaceProperties({0.85, 0.62, 0.02}, {0.85, 0.80, 0.55}, {0.85, 0.62, 0.02}, 150.0),
            SurfaceProperties({0.02, 0.10, 0.62}, {0.65, 0.70, 0.90}, {0.02, 0.10, 0.62}, 150.0),
            SurfaceProperties({0.72, 0.018, 0.025}, {0.85, 0.65, 0.65}, {0.72, 0.018, 0.025},
                              150.0),
            SurfaceProperties({0.28, 0.025, 0.48}, {0.75, 0.65, 0.85}, {0.28, 0.025, 0.48}, 150.0),
            SurfaceProperties({0.88, 0.24, 0.010}, {0.85, 0.70, 0.50}, {0.88, 0.24, 0.010}, 150.0),
            SurfaceProperties({0.015, 0.36, 0.085}, {0.65, 0.80, 0.65}, {0.015, 0.36, 0.085},
                              150.0),
            SurfaceProperties({0.24, 0.065, 0.018}, {0.65, 0.50, 0.35}, {0.24, 0.065, 0.018},
                              150.0),
            SurfaceProperties({0.012, 0.012, 0.015}, {0.60, 0.60, 0.65}, {0.012, 0.012, 0.015},
                              150.0),
            SurfaceProperties({0.92, 0.92, 0.88}, {0.88, 0.88, 0.88}, {0.92, 0.92, 0.88}, 160.0),
        };

        // ==================== FLOOR AND CEILING ====================
        auto floor = std::make_shared<Plane>();
        floor->setNormal({0, 1, 0});
        floor->setKnownPoint({0, 0, 0});
        floor->setColor(ceiling_material);
        world.addObject(floor);

        auto ceil = std::make_shared<Plane>();
        ceil->setNormal({0, -1, 0});
        ceil->setKnownPoint({0, 400, 0});
        ceil->setColor(floor_material);
        world.addObject(ceil);

        // ==================== WALLS ====================
        auto wall1 = std::make_shared<Plane>();
        wall1->setNormal({1, 0, 0});
        wall1->setKnownPoint({0, 0, 0});
        wall1->setColor(wall_material);
        world.addObject(wall1);

        auto wall2 = std::make_shared<Plane>();
        wall2->setNormal({0, 0, 1});
        wall2->setKnownPoint({0, 0, 0});
        wall2->setColor(wall_material);
        world.addObject(wall2);

        auto wall3 = std::make_shared<Plane>();
        wall3->setNormal({-1, 0, 0});
        wall3->setKnownPoint(center + center);
        wall3->setColor(wall_material);
        world.addObject(wall3);

        auto wall4 = std::make_shared<Plane>();
        wall4->setNormal({0, 0, -1});
        wall4->setKnownPoint(center + center);
        wall4->setColor(wall_material);
        world.addObject(wall4);

        // ==================== RUG ====================
        addBox(center + Vec3{0, 0.5, 0}, width + 100.0, 1.0, depth + 100.0, rug_material);

        // ==================== CUE RACK ====================
        const double rack_x = 100.0;
        const double rack_y_bot = 90.0;
        const double rack_y_top = 190.0;
        const double rack_z = 5.0;
        const double rack_width = 120.0;

        addBox(Vec3{rack_x, rack_y_top, rack_z}, rack_width, 4.0, 4.0, rack_wood);
        addBox(Vec3{rack_x, rack_y_bot, rack_z}, rack_width, 4.0, 4.0, rack_wood);
        addBox(Vec3{rack_x - rack_width / 2.0, (rack_y_bot + rack_y_top) / 2.0, rack_z}, 4.0,
               rack_y_top - rack_y_bot + 4.0, 4.0, rack_wood);
        addBox(Vec3{rack_x + rack_width / 2.0, (rack_y_bot + rack_y_top) / 2.0, rack_z}, 4.0,
               rack_y_top - rack_y_bot + 4.0, 4.0, rack_wood);

        const double rack_cue_length = 145.0;
        const double rack_cue_radius = 1.0;
        for (int i = 0; i < 5; i++) {
            double cx = rack_x - rack_width / 2.0 + 20.0 + i * ((rack_width - 40.0) / 4.0);
            Vec3 cue_base_pos{cx, rack_y_bot - 20.0, rack_z + 2.0};
            Vec3 cue_dir{0.0, 1.0, -0.025};
            auto rack_cue = std::make_shared<Cilinder>(cue_base_pos, rack_cue_radius,
                                                       rack_cue_length, cue_dir, cue_wood);
            world.addObject(rack_cue);
        }

        // ==================== TABLE STRUCTURE ====================
        auto table = std::make_shared<Group>(); 

        const double leg_radius = 6.0;
        const double leg_height = height - top_height;
        for (double x : {-width / 2.0 + 30.0, width / 2.0 - 30.0}) {
            for (double z : {-depth / 2.0 + 25.0, depth / 2.0 - 25.0}) {
                addCylinder(center + Vec3{x, 0, z}, leg_radius, leg_height, wood, {0, 1, 0},
                            2.0 * M_PI * leg_radius, table);
            }
        }

        const double apron_y = height - top_height - apron_height / 2.0;
        addBox(center + Vec3{0, apron_y, 0}, width + 2.0 * border, apron_height,
               depth + 2.0 * border, wood, 60, table);

        addBox(center + Vec3{0, height - top_height / 2.0, 0}, width, top_height, depth, felt, 0.0, table);

        const double frame_extra = 5.0;
        const double frame_box_height = frame_height + frame_extra;
        const double frame_y = height + frame_height / 2.0 - frame_extra / 2.0;

        for (double z : {-depth / 2.0 - border / 2.0, depth / 2.0 + border / 2.0}) {
            addBox(center + Vec3{0, frame_y, z}, width + 2.0 * border, frame_box_height, border,
                   wood, 60, table);
        }
        for (double x : {-width / 2.0 - border / 2.0, width / 2.0 + border / 2.0}) {
            addBox(center + Vec3{x, frame_y, 0}, border, frame_box_height, depth, wood, 60, table);
        }

        // ==================== POCKETS ====================
        const double pocket_radius = 6.0;
        const double pocket_height = 12.0;
        const double pocket_epsilon = 6.0;

        for (double x : {-width / 2.0, 0.0, width / 2.0}) {
            for (double z : {-depth / 2.0, depth / 2.0}) {
                Vec3 base = center + Vec3{x, height + pocket_epsilon - pocket_height, z};
                auto pocket = std::make_shared<Cilinder>(base, pocket_radius, pocket_height,
                                                         Vec3{0, 1, 0}, hole);
                table->addObject(pocket);
            }
        }

        world.addObject(table);

        // ==================== BALLS ====================
        const double ball_radius = 2.85;
        const double ball_spacing = 0.1;
        const double ball_diameter = 2.0 * ball_radius + ball_spacing;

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

        const double white_x = center.x + width / 2.0 - 50.0;
        const double white_y = height + ball_radius;
        auto white = std::make_shared<Sphere>();
        white->setRadius(ball_radius);
        white->setCenter({white_x, white_y, center.z});
        white->setColor(bolas[8]);
        world.addObject(white);

        // ==================== CUE ====================
        const double cue_tip_x = white_x + ball_radius + 5.0;
        const double cue_y = white_y;
        const double cue_z = center.z;

        const double cue_shaft_length = 85.0;
        const double cue_butt_length = 60.0;
        const double cue_shaft_radius = 0.9;
        const double cue_butt_radius = 1.6;

        const Vec3 cue_dir{1.0, 0.3, 0.0};

        Vec3 shaft_base{cue_tip_x, cue_y, cue_z};
        auto cue_shaft = std::make_shared<Cilinder>(shaft_base, cue_shaft_radius, cue_shaft_length,
                                                    cue_dir, cue_wood);
        world.addObject(cue_shaft);

        Vec3 butt_base = shaft_base + cue_dir.norm() * cue_shaft_length;
        auto cue_butt = std::make_shared<Cilinder>(butt_base, cue_butt_radius, cue_butt_length,
                                                   cue_dir, cue_wrap);
        world.addObject(cue_butt);

        // ==================== SIDE TABLE ====================
        auto side_table = std::make_shared<Group>();

        const double side_table_x = center.x + 250.0;
        const double side_table_z = center.z - 200.0;
        const double side_table_top_y = 75.0;
        const double side_table_size = 60.0;
        const double side_table_thick = 4.0;
        const double side_leg_radius = 2.0;
        const double side_leg_height = side_table_top_y - side_table_thick;

        addBox(Vec3{side_table_x, side_table_top_y - side_table_thick / 2.0, side_table_z},
               side_table_size, side_table_thick, side_table_size, wood, 30, side_table);

        for (double dx : {-side_table_size / 2.0 + 5.0, side_table_size / 2.0 - 5.0}) {
            for (double dz : {-side_table_size / 2.0 + 5.0, side_table_size / 2.0 - 5.0}) {
                addCylinder(Vec3{side_table_x + dx, 0, side_table_z + dz}, side_leg_radius,
                            side_leg_height, wood, {0, 1, 0}, 2.0 * M_PI * leg_radius, side_table);
            }
        }

        world.addObject(side_table);

        // ==================== GLASS ====================
        auto glass = std::make_shared<Group>();
        glass->setColor(glass_material);

        const Vec3 glass_position{side_table_x, side_table_top_y, side_table_z};

        auto glass_base =
            std::make_shared<Cilinder>(glass_position, 4.0, 1.5, Vec3{0, 1, 0}, glass_material);
        glass->addObject(glass_base);

        auto glass_stem = std::make_shared<Cilinder>(glass_position + Vec3{0, 1.5, 0}, 0.8, 7.5,
                                                     Vec3{0, 1, 0}, glass_material);
        glass->addObject(glass_stem);

        auto glass_bowl = std::make_shared<Cone>(glass_position + Vec3{0, 1.5 + 7.5 + 9, 0}, 5.0,
                                                 9.0, Vec3{0, -1, 0}, glass_material);
        glass->addObject(glass_bowl);

        world.addObject(glass);

        // ==================== CHALK ====================
        const double chalk_size = 2.5;
        auto chalk = std::make_shared<Box>(chalk_size, chalk_size, chalk_size);
        chalk->setColor(chalk_material);

        const Vec3 chalk_position{center.x + width / 2.0 + border / 2.0,
                                  height + frame_height + chalk_size / 2.0, center.z + 15.0};

        world.addObject(chalk->transformed(
            Mat4::translation(chalk_position.x, chalk_position.y, chalk_position.z)));

        // ==================== SCOREBOARD ====================
        const double sb_x = 450.0;
        const double sb_y = 160.0;
        const double sb_z = 5.0;
        const double sb_width = 180.0;
        const double sb_height = 80.0;
        const double sb_depth = 3.0;

        addBox(Vec3{sb_x, sb_y, sb_z}, sb_width, sb_height, sb_depth, slate_material);

        const double frame_w = 4.0;
        addBox(Vec3{sb_x, sb_y + sb_height / 2.0 + frame_w / 2.0, sb_z}, sb_width + 2 * frame_w,
               frame_w, sb_depth + 1, rack_wood);
        addBox(Vec3{sb_x, sb_y - sb_height / 2.0 - frame_w / 2.0, sb_z}, sb_width + 2 * frame_w,
               frame_w, sb_depth + 1, rack_wood);
        addBox(Vec3{sb_x - sb_width / 2.0 - frame_w / 2.0, sb_y, sb_z}, frame_w, sb_height,
               sb_depth + 1, rack_wood);
        addBox(Vec3{sb_x + sb_width / 2.0 + frame_w / 2.0, sb_y, sb_z}, frame_w, sb_height,
               sb_depth + 1, rack_wood);

        const double rail_len = 70.0;
        const double rail_y_p1 = sb_y + 18.0;
        const double rail_y_p2 = sb_y - 18.0;
        const double rail_x = sb_x;

        Vec3 rail1_base{rail_x - rail_len / 2.0, rail_y_p1, sb_z + sb_depth / 2.0 + 0.5};
        addCylinder(rail1_base, 0.5, rail_len, bead_rail_mat, Vec3{1, 0, 0});
        Vec3 rail2_base{rail_x - rail_len / 2.0, rail_y_p2, sb_z + sb_depth / 2.0 + 0.5};
        addCylinder(rail2_base, 0.5, rail_len, bead_rail_mat, Vec3{1, 0, 0});

        const int num_beads = 10;
        const double bead_radius = 1.6;
        const double bead_z = sb_z + sb_depth / 2.0 + 1.0;

        for (int i = 0; i < num_beads; i++) {
            double t = (i + 0.5) / num_beads;
            double bx = rail_x - rail_len / 2.0 + t * rail_len;

            auto b1 = std::make_shared<Sphere>();
            b1->setRadius(bead_radius);
            b1->setCenter({bx, rail_y_p1, bead_z});
            b1->setColor(bead_p1_mat);
            world.addObject(b1);

            auto b2 = std::make_shared<Sphere>();
            b2->setRadius(bead_radius);
            b2->setCenter({bx, rail_y_p2, bead_z});
            b2->setColor(bead_p2_mat);
            world.addObject(b2);
        }

        // ==================== LIGHTS ====================
        const double lamp_height = 220.0;

        for (double dx : {-80.0, 0.0, 80.0}) {
            Vec3 lamp_pos = Vec3{center.x + dx, lamp_height, center.z};

            auto pendant = std::make_shared<Light>(lamp_pos, Vec3{0.55, 0.48, 0.38});
            pendant->type = LightType::SPOT;
            pendant->direction = Vec3{0, -1, 0};
            pendant->angle = 70.0 * M_PI / 180.0;
            world.addLight(pendant);

            const double shade_top_y = lamp_height + 20.0;
            const double cord_length = 400.0 - shade_top_y;
            addCylinder(Vec3{lamp_pos.x, shade_top_y, lamp_pos.z}, 0.3, cord_length, wood);

            auto shade =
                std::make_shared<Cone>(lamp_pos, 12.0, 20.0, Vec3{0, 1, 0}, shade_material);
            world.addObject(shade);
        }

        world.setAmbientLight({0.5, 0.5, 0.5});
    }
};

} // namespace cg
