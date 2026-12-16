
#pragma once

#include "general_utils/mat4.hpp"
#include "shapes/cilinder.hpp"
#include "shapes/cone.hpp"
#include "shapes/shape.hpp"
#include "shapes/sphere.hpp"

#include <limits>
#include <memory>
#include <vector>

namespace cg {

class Group : public Shape {
  public:
    std::vector<std::shared_ptr<Shape>> objects;
    cg::Mat4 inverse_matrix;

    const char* typeName() const override { return "Grupo"; }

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
                // Se o filho for outro Group, ele já preencheu o objeto mais interno
                if (!candidate.hit)
                    candidate.hit = object.get();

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
            if (dynamic_cast<cg::Sphere*>(object.get()) != nullptr ||
                dynamic_cast<cg::Cilinder*>(object.get()) != nullptr ||
                dynamic_cast<cg::Cone*>(object.get()) != nullptr) {
                result->addObject(object->transformed(matrix));
            } else {
                result->addObject(object->transformed(inverse_matrix));
            }
        }

        return result;
    }
};

} // namespace cg
