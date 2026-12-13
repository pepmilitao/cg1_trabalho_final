#pragma once

#include "general_utils/vec3.hpp"

#include "scene_utils/light.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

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
        sphere->setCenter({0, 0, 0});
        sphere->setColor(
            SurfaceProperties({0.8, 0.2, 0.2}, {0.8, 0.8, 0.8}, {0.1, 0.1, 0.1}, 20.0));

        world.addObject(sphere);

        // Luz
        auto light = std::make_shared<Light>(Vec3{100, 150, 100}, Vec3{0.8, 0.8, 0.8});

        world.addLight(light);

        world.setAmbientLight({0.15, 0.15, 0.15});
    }
};

} // namespace cg
