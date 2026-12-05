#version 450 core

#define MAX_LIGHTS 7

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec3 aNormal;

out vec2 vTexCoord;
out vec3 vWorldPosition;
out vec3 vWorldNormal;
out vec4 vLightSpacePositions[MAX_LIGHTS];

uniform mat4 uPerspectiveProjection;
uniform mat4 uView;
uniform mat4 uModel;
uniform mat4 uLightSpaceMatrices[MAX_LIGHTS];

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    
    for (int i = 0; i < MAX_LIGHTS; ++i)
    {
        vLightSpacePositions[i] = uLightSpaceMatrices[i] * worldPosition;
    }

    vWorldPosition = worldPosition.xyz;
    vWorldNormal = mat3(transpose(inverse(uModel))) * aNormal;
    vTexCoord = aTexCoord;
    
    gl_Position = uPerspectiveProjection * uView * worldPosition;
}