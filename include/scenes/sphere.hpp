#pragma once

#include "general_utils/vec3.hpp"

#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

#include "shapes/plane.hpp"
#include "shapes/sphere.hpp"

#include <memory>

namespace cg {

class SphereScene {
  private:
    World& world;

  public:
    explicit SphereScene(World& world) : world(world) {
        // Esfera
        auto sphere = std::make_shared<Sphere>();
        sphere->setRadius(50.0);
        sphere->setCenter({100, 100, 100});
        sphere->setColor(
            SurfaceProperties({0.8, 0.2, 0.2}, {0.8, 0.8, 0.8}, {0.1, 0.1, 0.1}, 20.0));
        auto plane = std::make_shared<Plane>();
        plane->setNormal({0, 0, 1});
        plane->setKnownPoint({0, 0, 0});
        plane->setColor(SurfaceProperties({0.2, 0.8, 0.2}, {0.8, 0.8, 0.8}, {0.1, 0.1, 0.1}, 20.0));

        world.addObject(sphere);
        world.addObject(plane);

        // Luz
        auto light = std::make_shared<Light>(Vec3{200, 250, 200}, Vec3{0.8, 0.8, 0.8});

        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};

} // namespace cg
