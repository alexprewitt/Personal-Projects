// =============================================================================
// File: Texture.cpp
// System: Render / Assets
// =============================================================================

#include "engine/Render/Texture.h"

#include "engine/Core/Log.h"

#include <glad/gl.h>

#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace engine {

Texture::~Texture() {
    if (m_textureId != 0) {
        glDeleteTextures(1, &m_textureId);
        m_textureId = 0;
    }
}

bool Texture::CreateCheckerboard(int size, int cells, unsigned char colorA[3], unsigned char colorB[3]) {
    std::vector<unsigned char> pixels(static_cast<size_t>(size * size * 3));
    const int cellSize = size / cells;

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const bool useA = ((x / cellSize) + (y / cellSize)) % 2 == 0;
            const unsigned char* color = useA ? colorA : colorB;
            const size_t idx = static_cast<size_t>((y * size + x) * 3);
            pixels[idx + 0] = color[0];
            pixels[idx + 1] = color[1];
            pixels[idx + 2] = color[2];
        }
    }

    if (m_textureId == 0) {
        glGenTextures(1, &m_textureId);
    }

    glBindTexture(GL_TEXTURE_2D, m_textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    LE_LOG_INFO("Procedural checkerboard texture created.");
    return true;
}

bool Texture::LoadFromFile(const std::string& path) {
    stbi_set_flip_vertically_on_load(true);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (!data) {
        LE_LOG_ERROR("Failed to load texture: " + path + " — " + stbi_failure_reason());
        return false;
    }

    GLenum format = GL_RGB;
    if (channels == 1) format = GL_RED;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;

    if (m_textureId == 0) {
        glGenTextures(1, &m_textureId);
    }

    glBindTexture(GL_TEXTURE_2D, m_textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    LE_LOG_INFO("Texture loaded: " + path + " (" + std::to_string(width) + "x" + std::to_string(height) + ")");
    return true;
}

void Texture::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_textureId);
}

} // namespace engine
