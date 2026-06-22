// =============================================================================
// File: Mesh.cpp
// System: Render
// =============================================================================
// VAO/VBO/EBO upload pattern — study this file to understand how CPU vertex
// data becomes a draw call on the GPU.
// =============================================================================

#include "engine/Render/Mesh.h"

#include "engine/Core/Assert.h"
#include "engine/Core/Log.h"

#include <glad/gl.h>

#include <cstddef>

namespace engine {

Mesh::~Mesh() {
    Destroy();
}

Mesh::Mesh(Mesh&& other) noexcept
    : m_vao(other.m_vao)
    , m_vbo(other.m_vbo)
    , m_ebo(other.m_ebo)
    , m_indexCount(other.m_indexCount) {
    other.m_vao = 0;
    other.m_vbo = 0;
    other.m_ebo = 0;
    other.m_indexCount = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        Destroy();
        m_vao = other.m_vao;
        m_vbo = other.m_vbo;
        m_ebo = other.m_ebo;
        m_indexCount = other.m_indexCount;
        other.m_vao = 0;
        other.m_vbo = 0;
        other.m_ebo = 0;
        other.m_indexCount = 0;
    }
    return *this;
}

void Mesh::Destroy() {
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
        glDeleteBuffers(1, &m_ebo);
        m_vao = 0;
        m_vbo = 0;
        m_ebo = 0;
        m_indexCount = 0;
    }
}

void Mesh::Upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    Destroy();

    m_indexCount = static_cast<unsigned int>(indices.size());

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    // VBO — vertex data
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                 vertices.data(),
                 GL_STATIC_DRAW);

    // EBO — index data (stored in VAO state)
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)),
                 indices.data(),
                 GL_STATIC_DRAW);

    // Attribute 0: position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, position)));

    // Attribute 1: normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, normal)));

    // Attribute 2: texcoord
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, texCoord)));

    glBindVertexArray(0);
}

void Mesh::SetPrimitiveLines() {
    m_primitiveType = GL_LINES;
}

void Mesh::Draw() const {
    LE_ASSERT(m_vao != 0, "Draw called on invalid mesh.");
    glBindVertexArray(m_vao);
    glDrawElements(static_cast<GLenum>(m_primitiveType),
                   static_cast<GLsizei>(m_indexCount),
                   GL_UNSIGNED_INT,
                   nullptr);
    glBindVertexArray(0);
}

Mesh Mesh::CreateCube(float size) {
    const float h = size * 0.5f;

    // Normals are axis-aligned per face for future lighting tutorials.
    std::vector<Vertex> vertices = {
        // Front (+Z)
        {{-h, -h,  h}, {0, 0, 1}, {0, 0}}, {{ h, -h,  h}, {0, 0, 1}, {1, 0}},
        {{ h,  h,  h}, {0, 0, 1}, {1, 1}}, {{-h,  h,  h}, {0, 0, 1}, {0, 1}},
        // Back (-Z)
        {{ h, -h, -h}, {0, 0, -1}, {0, 0}}, {{-h, -h, -h}, {0, 0, -1}, {1, 0}},
        {{-h,  h, -h}, {0, 0, -1}, {1, 1}}, {{ h,  h, -h}, {0, 0, -1}, {0, 1}},
        // Left (-X)
        {{-h, -h, -h}, {-1, 0, 0}, {0, 0}}, {{-h, -h,  h}, {-1, 0, 0}, {1, 0}},
        {{-h,  h,  h}, {-1, 0, 0}, {1, 1}}, {{-h,  h, -h}, {-1, 0, 0}, {0, 1}},
        // Right (+X)
        {{ h, -h,  h}, {1, 0, 0}, {0, 0}}, {{ h, -h, -h}, {1, 0, 0}, {1, 0}},
        {{ h,  h, -h}, {1, 0, 0}, {1, 1}}, {{ h,  h,  h}, {1, 0, 0}, {0, 1}},
        // Top (+Y)
        {{-h,  h,  h}, {0, 1, 0}, {0, 0}}, {{ h,  h,  h}, {0, 1, 0}, {1, 0}},
        {{ h,  h, -h}, {0, 1, 0}, {1, 1}}, {{-h,  h, -h}, {0, 1, 0}, {0, 1}},
        // Bottom (-Y)
        {{-h, -h, -h}, {0, -1, 0}, {0, 0}}, {{ h, -h, -h}, {0, -1, 0}, {1, 0}},
        {{ h, -h,  h}, {0, -1, 0}, {1, 1}}, {{-h, -h,  h}, {0, -1, 0}, {0, 1}},
    };

    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20
    };

    Mesh mesh;
    mesh.Upload(vertices, indices);
    return mesh;
}

Mesh Mesh::CreatePlane(float width, float depth, int subdivisions) {
    subdivisions = subdivisions < 1 ? 1 : subdivisions;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float halfW = width * 0.5f;
    const float halfD = depth * 0.5f;

    for (int z = 0; z <= subdivisions; ++z) {
        for (int x = 0; x <= subdivisions; ++x) {
            const float u = static_cast<float>(x) / subdivisions;
            const float v = static_cast<float>(z) / subdivisions;

            Vertex vert{};
            vert.position = {
                -halfW + u * width,
                0.0f,
                -halfD + v * depth
            };
            vert.normal = {0.0f, 1.0f, 0.0f};
            vert.texCoord = {u, v};
            vertices.push_back(vert);
        }
    }

    const int vertsPerRow = subdivisions + 1;
    for (int z = 0; z < subdivisions; ++z) {
        for (int x = 0; x < subdivisions; ++x) {
            const unsigned int i0 = static_cast<unsigned int>(z * vertsPerRow + x);
            const unsigned int i1 = i0 + 1;
            const unsigned int i2 = i0 + static_cast<unsigned int>(vertsPerRow);
            const unsigned int i3 = i2 + 1;

            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }

    Mesh mesh;
    mesh.Upload(vertices, indices);
    return mesh;
}

Mesh Mesh::CreateGrid(int lines, float spacing) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float extent = lines * spacing * 0.5f;
    unsigned int index = 0;

    for (int i = -lines; i <= lines; ++i) {
        const float offset = static_cast<float>(i) * spacing;

        vertices.push_back({{-extent, 0, offset}, {0, 1, 0}, {0, 0}});
        vertices.push_back({{ extent, 0, offset}, {0, 1, 0}, {1, 0}});
        indices.push_back(index++);
        indices.push_back(index++);

        vertices.push_back({{offset, 0, -extent}, {0, 1, 0}, {0, 0}});
        vertices.push_back({{offset, 0,  extent}, {0, 1, 0}, {1, 0}});
        indices.push_back(index++);
        indices.push_back(index++);
    }

    Mesh mesh;
    mesh.Upload(vertices, indices);
    mesh.SetPrimitiveLines();
    return mesh;
}

} // namespace engine
