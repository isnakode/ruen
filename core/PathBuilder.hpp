#pragma once

#include "../core/types.hpp"
#include "../core/utility.hpp"

enum class PathType { M, L, H, V, Z };
struct PathCommand {
  PathType type;
  std::array<float, 2> params;
};

struct PathBlueprint {
  size_t id;
  vector<PathCommand> commands;
};

class PathBuilder {
  PathBlueprint pb;

 public:
  PathBuilder& m(Point point) {
    pb.commands.push_back(PathCommand(PathType::M, {{point.x, point.y}}));
    HashUtils::combineAll(pb.id, (int)PathType::M, point.x, point.y);
    return *this;
  }
  PathBuilder& l(Point point) {
    pb.commands.push_back(PathCommand(PathType::L, {{point.x, point.y}}));
    HashUtils::combineAll(pb.id, (int)PathType::L, point.x, point.y);
    return *this;
  }
  PathBuilder& h(float x) {
    pb.commands.push_back(PathCommand(PathType::H, {{x}}));
    HashUtils::combineAll(pb.id, (int)PathType::H, x);
    return *this;
  }
  PathBuilder& v(float y) {
    pb.commands.push_back(PathCommand(PathType::V, {{y}}));
    HashUtils::combineAll(pb.id, (int)PathType::V, y);
    return *this;
  }
  PathBuilder& z() {
    pb.commands.push_back(PathCommand(PathType::Z, {}));
    HashUtils::combineAll(pb.id, (int)PathType::Z);
    return *this;
  }
  PathBlueprint build() { return std::move(pb); }
};

// save gambar dengan prefix
// file:
// network:
// memory:

// tambah geometry cache: M1 1L7 8H6
