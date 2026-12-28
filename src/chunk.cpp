#include "vertex.h"
#include "chunk.h"
#include "block.h"

#include <glm/glm.hpp>

#include <memory>
#include <array>

Chunk::Chunk(glm::ivec2 coords) :
    chunkCoordinates(coords)
{
    // Generate some basic terrain
    for (unsigned int x = 0; x < SIZE; x++) 
    {
        for (unsigned int y = 0; y < SIZE; y++) 
        {
            for (unsigned int z = 0; z < SIZE; z++) 
            {
                auto func = [](unsigned int x, unsigned int z) {
                    return 8 * sin(static_cast<float>(x) / (16 / 3.14159)) * sin(static_cast<float>(z) / (16 / 3.14159));
                };
                bool isSolid = func(x, z) < static_cast<float>(y);
                blocks[x][y][z] = isSolid ? BlockType::AIR : BlockType::GRASS;
            }
        }
    }
}

BlockType Chunk::GetBlockType(int x, int y, int z) const 
{
    // TODO: check adjacent chunks
    if (x >= SIZE || x < 0 || y >= SIZE || y < 0 || z >= SIZE || z < 0)
        return BlockType::AIR;

    return blocks[x][y][z];
}

// that's a true c++ function right there
std::vector<Vertex> Chunk::BuildVertices() const
{
    std::vector<Vertex> vertices;

    for (unsigned int x = 0; x < SIZE; x++) 
    {
        for (unsigned int y = 0; y < SIZE; y++) 
        {
            for (unsigned int z = 0; z < SIZE; z++) 
            {
                // FOR EACH BLOCK //
                BlockType block = GetBlockType(x, y, z);
                if (block == BlockType::AIR) continue;

                for (Face face : FACES)
                {
                    BlockType offsetBlock = GetBlockType(x + face.offset.x, y + face.offset.y, z + face.offset.z);
                    if (offsetBlock == BlockType::AIR) // we should render the face
                    {
                        for (Vertex v : face.vertices) 
                        {
                            v.position += glm::vec3(x, y, z);
                            vertices.push_back(v);
                        }
                    }
                }
            }
        }
    }

    return vertices;
}

// returns the integer offset from the world origin
glm::ivec2 Chunk::GetOffset() const
{
    return glm::ivec2(chunkCoordinates.x * SIZE, chunkCoordinates.y * SIZE);
}

bool Chunk::IsWithinCameraFrustum(std::array<glm::vec4, 6> planes) const
{
    glm::ivec2 offset = GetOffset();

    glm::vec3 min(offset.x - 0.5f, -0.5f, offset.y - 0.5f);
    glm::vec3 max = min + glm::vec3(Chunk::SIZE);

    for (const glm::vec4& plane : planes) {
        glm::vec3 corner(plane.x >= 0 ? max.x : min.x,
                        plane.y >= 0 ? max.y : min.y,
                        plane.z >= 0 ? max.z : min.z);
        if (glm::dot(glm::vec3(plane), corner) + plane.w < 0)
            return false;
    }

    return true;
}

void Chunk::RebuildMesh()
{
    std::vector<Vertex> vertices = BuildVertices();
    mesh = std::make_unique<Mesh>(vertices);
}

void Chunk::Draw() const
{
    if (mesh) 
    {
        mesh->Draw();
    }
}