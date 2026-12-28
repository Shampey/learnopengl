#pragma once

#include "vertex.h"

#include <glm/glm.hpp>

#include <array>

enum class BlockType
{
    AIR, // default value since it's the first in the enum
    GRASS,
    STONE,
};

struct Face
{
    glm::ivec3 offset;
    std::array<Vertex, 6> vertices;
};

extern const std::array<Face, 6> FACES;