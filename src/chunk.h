#pragma once

#include "vertex.h"
#include "block.h"

class Chunk
{
public:
    static constexpr int SIZE = 16;

    Chunk();

    BlockType get(int x, int y, int z) const;
    std::vector<Vertex> buildVertices() const;
private:
    BlockType blocks[SIZE][SIZE][SIZE] = {}; // all blocks are initialized to air
};