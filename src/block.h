#pragma once

#include <glm/glm.hpp>

enum class BlockType 
{
    Grass,
    Stone,
};

struct Block 
{
    glm::vec3 position;
    BlockType type;
};