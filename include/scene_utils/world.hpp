#pragma once
#include <vector>
#include <memory>
#include "shapes/shape.hpp"
#include "scene_utils/light.hpp"
#include "general_utils/vec3.hpp"

class World {
      private:
        std::vector<std::shared_ptr<Shape>> objects;
        std::vector<Light> lights;
        Vec3 ambient_light;

      public:
        World() = default;

        void addObject(std::shared_ptr<Shape> shape) {
            objects.push_back(shape);
        }

        void addLight(const Light &light) {
            lights.push_back(light);
        }

        void setAmbientLight(const Vec3 &amb) { ambient_light = amb; }
        void setObjects(const std::vector<std::shared_ptr<Shape>> &objs) { objects = objs; }
        void setLights(const std::vector<Light> &l) { lights = l; }

        const std::vector<std::shared_ptr<Shape>>& getObjects() const { return objects; }
        const std::vector<Light>& getLights() const { return lights; }
        Vec3 getAmbientLight() const { return ambient_light; }

        void clear() {
            objects.clear();
            lights.clear();
        }
};
