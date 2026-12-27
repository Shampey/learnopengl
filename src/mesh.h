#pragma once

#include "vertex.h"

class Mesh
{
public:
    Mesh(const std::vector<Vertex>& vertices);
    ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    void draw() const;

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;
};