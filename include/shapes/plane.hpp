#pragma once
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/shape.hpp"
#include <cmath>

class Plane : public Shape {
      private:
        Vec3 normal;
        Vec3 known_point;

      public:
        Plane();

        void setNormal(const Vec3 &n) { normal = n; }
        void setKnownPoint(const Vec3 &kp) { known_point = kp; }

        void setColor(Color c) { this->color = c; }

        bool intercepts(Ray &ray, Interseption &interseption) override {
            double top = (known_point - ray.origin).dot(normal);
            double bottom = ray.direction.dot(normal);
            if (bottom == 0.0)
                return false;
            double t = top / bottom;
            if (t < 0)
                return false;
            interseption.point = ray.at(t);
            interseption.normal = normal;
            interseption.t = t;
            return true;
        }
};
