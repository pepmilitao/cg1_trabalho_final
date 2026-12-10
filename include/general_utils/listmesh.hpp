#pragma once
#include "general_utils/vec3.hpp"
#include <vector>

namespace cg {
class ListMesh {
  public:
    std::vector<Vec3> vertices;
    std::vector<std::vector<int>> faces;

    ListMesh() = default;

    ListMesh(const std::vector<Vec3>& vertices, const std::vector<std::vector<int>>& faces)
        : vertices{vertices}, faces{faces} {}
};
} // namespace cg
