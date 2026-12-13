#pragma once
#include "general_utils/vec3.hpp"

namespace cg {
enum LightType {
    POINT,
    SPOT,
    DIRECT,
};
class Light {
  public:
    Vec3 position;
    Vec3 intensity;
    LightType type = LightType::POINT;

    // Para SPOT e DIRECT
    Vec3 direction = {-1, -1, 0};

    // Para SPOT
    double angle = 20.0 * M_PI / 180.0;

    // Construtor padrão (posiciona na origem com intensidade branca 1.0)
    Light() : position(0.0, 0.0, 0.0), intensity(1.0, 1.0, 1.0) {}

    // Construtor informando apenas a posição
    Light(const Vec3& position) : position(position), intensity(1.0, 1.0, 1.0) {}

    // Construtor completo (posição e intensidade)
    Light(const Vec3& position, const Vec3& intensity) : position(position), intensity(intensity) {}
};
} // namespace cg
