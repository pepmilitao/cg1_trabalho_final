#pragma once

#include "material_utils/material.hpp"

namespace cg {
class SolidMaterial : public Material {
  private:
    Color color;

  public:
    SolidMaterial(const Color& color) : color{color} {}

    Color getColor(double u, double v) const override {
        return color;
    }
};
} // namespace cg
