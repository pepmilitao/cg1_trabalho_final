#pragma once
#include "general_utils/vec3.hpp"

class Light {
      public:
        Vec3 position;
        Vec3 intensity;

        // Construtor padrão (posiciona na origem com intensidade branca 1.0)
        Light()
            : position(0.0, 0.0, 0.0), intensity(1.0, 1.0, 1.0) {}

        // Construtor informando apenas a posição
        Light(const Vec3 &position)
            : position(position), intensity(1.0, 1.0, 1.0) {}

        // Construtor completo (posição e intensidade)
        Light(const Vec3 &position, const Vec3 &intensity)
            : position(position), intensity(intensity) {}

        // Setters inline
        void setPosition(const Vec3 &p) { position = p; }
        void setIntensity(const Vec3 &i) { intensity = i; }
};
