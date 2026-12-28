#include "vertex.h"
#include "chunk.h"
#include "block.h"

#include <glm/glm.hpp>

Chunk::Chunk() 
{
    for (unsigned int x = 0; x < SIZE; x++) 
    {
        for (unsigned int y = 0; y < 4; y++) 
        {
            for (unsigned int z = 0; z < SIZE; z++) 
            {
                blocks[x][y][z] = (y == 3) ? BlockType::GRASS : BlockType::STONE;
            }
        }
    }
}

BlockType Chunk::get(int x, int y, int z) const 
{
    if (x >= SIZE || x < 0 || y >= SIZE || y < 0 || z >= SIZE || z < 0)
        return BlockType::AIR;

    return blocks[x][y][z];
}

// that's a true c++ function right there
std::vector<Vertex> Chunk::buildVertices() const
{
    std::vector<Vertex> vertices;

    for (unsigned int x = 0; x < SIZE; x++) 
    {
        for (unsigned int y = 0; y < SIZE; y++) 
        {
            for (unsigned int z = 0; z < SIZE; z++) 
            {
                // FOR EACH BLOCK //
                BlockType block = get(x, y, z);
                if (block == BlockType::AIR) continue;

                for (Face face : FACES)
                {
                    BlockType offsetBlock = get(x + face.offset.x, y + face.offset.y, z + face.offset.z);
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