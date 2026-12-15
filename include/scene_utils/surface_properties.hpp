#pragma once

#include "general_utils/texture.hpp"
#include "general_utils/vec3.hpp"

#include <memory>

namespace cg {
class SurfaceProperties {
  public:
    Vec3 k_dif;
    Vec3 k_esp;
    Vec3 k_amb;
    double alpha = 1.0;

    std::shared_ptr<Texture> texture;

    SurfaceProperties() = default;

    SurfaceProperties(Vec3 k_dif, Vec3 k_esp, Vec3 k_amb, double alpha)
        : k_dif{k_dif}, k_esp{k_esp}, k_amb{k_amb}, alpha{alpha} {}
};
} // namespace cg
