
#pragma once

#include "shapes/shape.hpp"

#include <limits>
#include <memory>
#include <vector>

namespace cg {

class Group : public Shape {
  public:
    std::vector<std::shared_ptr<Shape>> objects;

    void addObject(const std::shared_ptr<Shape>& object) {
        objects.push_back(object);
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption closest;
        closest.t = std::numeric_limits<double>::infinity();

        bool found = false;

        for (const auto& object : objects) {
            Interseption candidate;

            if (object->intercepts(ray, candidate) && candidate.t > 1e-8 &&
                candidate.t < closest.t) {
                closest = candidate;
                found = true;
            }
        }

        if (!found)
            return false;

        interseption = closest;
        return true;
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Group>();

        result->setColor(this->color);

        for (const auto& object : objects) {
            result->addObject(object->transformed(matrix));
        }

        return result;
    }
};

} // namespace cg
