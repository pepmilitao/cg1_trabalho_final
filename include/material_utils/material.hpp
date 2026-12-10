#pragma once
#include "material_utils/color.hpp"

namespace cg {
class Material {
  public:
    virtual ~Material() = default;

    virtual Color getColor(double u, double v) const = 0;
};
} // namespace cg
