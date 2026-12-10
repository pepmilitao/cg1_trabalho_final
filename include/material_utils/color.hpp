#pragma once

#include "general_utils/vec3.hpp"

namespace cg {
class Color {
  private:
    Vec3 k_dif;
    Vec3 k_esp;
    Vec3 k_amb;
    double alpha = 1.0;

  public:
    Color() = default;

    Color(Vec3 k_dif, Vec3 k_esp, Vec3 k_amb, double alpha)
        : k_dif{k_dif}, k_esp{k_esp}, k_amb{k_amb}, alpha{alpha} {}

    const Vec3& getDiffuse() const {
        return k_dif;
    }
    const Vec3& getSpecular() const {
        return k_esp;
    }
    const Vec3& getAmbient() const {
        return k_amb;
    }
    double getAlpha() const {
        return alpha;
    }
};
} // namespace cg
