#pragma once

// =============================================================================
// File: Mesh.h
// System: Render
// =============================================================================
// GPU mesh abstraction: owns VAO/VBO/EBO and knows how many indices to draw.
// Includes procedural builders for common primitives (cube, plane, grid).
//
// Vertex layout matches basic.vert: position (3) + normal (3) + texcoord (2).
//
// When to edit: Add tangent data, instancing, or dynamic mesh updates.
// === SAFE TO EXPAND: add more primitive mesh builders here ===
// === FUTURE UPGRADE: OBJ loader produces Mesh objects via ResourceManager ===
// =============================================================================

#include <glm/glm.hpp>
#include <vector>

namespace engine {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

class Mesh {
public:
    Mesh() = default;
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void Upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void SetPrimitiveLines();
    void Draw() const;

    bool IsValid() const { return m_vao != 0; }
    static unsigned int GetVertexStride() { return sizeof(Vertex); }

    // --- Procedural geometry factories ---------------------------------------
    static Mesh CreateCube(float size = 1.0f);
    static Mesh CreatePlane(float width, float depth, int subdivisions = 1);
    static Mesh CreateGrid(int lines, float spacing);

private:
    void Destroy();

    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
    unsigned int m_indexCount = 0;
    unsigned int m_primitiveType = 0x0004; // GL_TRIANGLES — avoid including GL headers here
};

} // namespace engine
