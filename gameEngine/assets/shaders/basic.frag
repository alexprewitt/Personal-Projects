#version 330 core

// =============================================================================
// basic.frag — Simple color or textured output
// =============================================================================
// uUseTexture toggles between solid uColor and sampled texture.
// === FUTURE UPGRADE: add lighting calculations using vWorldNormal ===========
// =============================================================================

in vec3 vWorldNormal;
in vec2 vTexCoord;
in vec3 vWorldPos;

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform int uUseTexture;

out vec4 FragColor;

void main()
{
    vec3 albedo = uColor;

    if (uUseTexture == 1) {
        albedo *= texture(uTexture, vTexCoord).rgb;
    }

    // Simple fake ambient shading hint using normal Y — placeholder until Phase 2 lighting
    float shade = 0.65 + 0.35 * clamp(vWorldNormal.y * 0.5 + 0.5, 0.0, 1.0);
    FragColor = vec4(albedo * shade, 1.0);
}
