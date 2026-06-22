#pragma once

// =============================================================================
// File: Texture.h
// System: Render / Assets
// =============================================================================
// 2D texture loaded from disk via stb_image. Used by the basic shader's
// sampler2D uTexture when uUseTexture is true.
//
// When to edit: Add cubemaps, render targets, or texture arrays.
// =============================================================================

#include <string>

namespace engine {

class Texture {
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    bool LoadFromFile(const std::string& path);
    bool CreateCheckerboard(int size, int cells, unsigned char colorA[3], unsigned char colorB[3]);
    void Bind(unsigned int slot = 0) const;

    unsigned int GetId() const { return m_textureId; }
    bool IsValid() const { return m_textureId != 0; }

private:
    unsigned int m_textureId = 0;
};

} // namespace engine
