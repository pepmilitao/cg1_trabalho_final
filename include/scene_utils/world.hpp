#pragma once
#include "general_utils/vec3.hpp"
#include "scene_utils/light.hpp"
#include "shapes/shape.hpp"
#include <memory>
#include <vector>

namespace cg {
class World {
  public:
    std::vector<std::shared_ptr<Shape>> objects;
    std::vector<std::shared_ptr<Light>> lights;
    Vec3 ambient_light;

    World() = default;

    void addObject(std::shared_ptr<Shape> shape) {
        objects.push_back(shape);
    }

    void addLight(std::shared_ptr<Light> light) {
        lights.push_back(light);
    }

    void setAmbientLight(const Vec3& amb) {
        ambient_light = amb;
    }
    void setObjects(const std::vector<std::shared_ptr<Shape>>& objs) {
        objects = objs;
    }
    void setObject(const std::shared_ptr<Shape>& obj, int indice) {
        if (indice >= 0 && indice < objects.size()) {
            objects[indice] = obj;
        }
    }
    void setLights(const std::vector<std::shared_ptr<Light>>& l) {
        lights = l;
    }
    void removeLight(int index) {
        if (index >= 0 && index < static_cast<int>(lights.size())) {
            lights.erase(lights.begin() + index);
        }
    }

    const std::vector<std::shared_ptr<Shape>>& getObjects() const {
        return objects;
    }
    const std::vector<std::shared_ptr<Light>>& getLights() const {
        return lights;
    }
    Vec3 getAmbientLight() const {
        return ambient_light;
    }

    void clear() {
        objects.clear();
        lights.clear();
    }
};
} // namespace cg
