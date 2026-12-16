#include "general_utils/vec3.hpp"

namespace cg {
class Shape;

class Interseption {
  public:
    Vec3 point;
    Vec3 normal;
    double t;

    // Objeto realmente atingido quando a forma testada é um Group (nullptr nos demais)
    const Shape* hit = nullptr;
};
} // namespace cg
