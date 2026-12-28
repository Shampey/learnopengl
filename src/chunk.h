#pragma once

#include "vertex.h"
#include "block.h"
#include "mesh.h"

#include <glm/glm.hpp>

#include <memory>
#include <array>

class Chunk
{
public:
    static constexpr int SIZE = 16;

    // TODO: cubic chunks?
    explicit Chunk(glm::ivec2 coords);

    // TODO: private these two?
    BlockType GetBlockType(int x, int y, int z) const;
    std::vector<Vertex> BuildVertices() const;

    glm::ivec2 GetOffset() const;
    bool IsWithinCameraFrustum(std::array<glm::vec4, 6> planes) const;

    void RebuildMesh();
    void Draw() const;
private:
    glm::ivec2 chunkCoordinates; // y is z
    std::unique_ptr<Mesh> mesh;
    BlockType blocks[SIZE][SIZE][SIZE] = {}; // all blocks are initialized to air
};
