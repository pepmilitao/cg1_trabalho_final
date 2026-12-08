#pragma once
#include "general_utils/vec3.hpp"
#include "scene_utils/color.hpp"
#include "scene_utils/interseption.hpp"
#include "scene_utils/ray.hpp"

class Shape {
      public:
        Color color;

        // Construtor padrão (sem argumentos) e construtor com cor
        Shape() = default;
        Shape(Color color);
        virtual ~Shape();

        // Setter de cor herdado por todas as formas derivadas
        void setColor(Color c) { this->color = c; }

        double lowerNotNegative(double t1, double t2) {
            if (t1 >= 0 and t2 >= 0)
                return t1 < t2 ? t1 : t2;
            if (t1 < 0)
                return t2 >= 0 ? t2 : -1.0;
            return t1;
        }

        virtual bool intercepts(Ray &ray, Interseption &interseption) = 0;
};
