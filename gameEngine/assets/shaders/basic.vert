#version 330 core

// =============================================================================
// basic.vert — Standard MVP vertex shader
// =============================================================================
// Inputs match Mesh vertex layout: location 0=pos, 1=normal, 2=uv
// Outputs world-space normal for future lighting tutorials.
// =============================================================================

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldNormal;
out vec2 vTexCoord;
out vec3 vWorldPos;

void main()
{
    vec4 worldPos = uModel * vec4(aPosition, 1.0);
    vWorldPos = worldPos.xyz;

    // Normal matrix for non-uniform scale — good habit for later lighting
    mat3 normalMatrix = mat3(transpose(inverse(uModel)));
    vWorldNormal = normalize(normalMatrix * aNormal);

    vTexCoord = aTexCoord;
    gl_Position = uProjection * uView * worldPos;
}
