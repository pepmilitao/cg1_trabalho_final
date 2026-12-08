#pragma once
#include "general_utils/vec3.hpp"

class Ray {
      public:
        Vec3 origin;
        Vec3 direction;

        // Construtor padrão (raio na origem apontando para -Z por padrão)
        Ray() : origin(0.0, 0.0, 0.0), direction(0.0, 0.0, -1.0) {}

        // Construtor com parâmetros
        Ray(const Vec3 &origin, const Vec3 &direction)
            : origin(origin), direction(direction) {}

        // Setters para os atributos
        void setOrigin(const Vec3 &o) { origin = o; }
        void setDirection(const Vec3 &d) { direction = d; }

        // Retorna o ponto no raio na distância 't': P(t) = P0 + t * direction
        Vec3 at(double t) const {
            return origin + direction * t;
        }
};
