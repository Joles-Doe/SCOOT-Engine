#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in ivec4 aBoneIds;
layout(location = 4) in vec4 aBoneWeights;

out vec2 vTexCoord;
out vec3 vWorldPosition;
out vec3 vWorldNormal;

uniform mat4 uPerspectiveProjection;
uniform mat4 uView;
uniform mat4 uModel;
uniform bool uHasBones;
uniform mat4 uBones[100];

void main()
{
    mat4 skin = mat4(1.0);
    if (uHasBones)
    {
        skin = mat4(0.0);
        float totalWeight = 0.0;
        for (int i = 0; i < 4; ++i)
        {
            if (aBoneIds[i] >= 0 && aBoneWeights[i] > 0.0)
            {
                skin += aBoneWeights[i] * uBones[aBoneIds[i]];
                totalWeight += aBoneWeights[i];
            }
        }
        if (totalWeight == 0.0) skin = mat4(1.0);
    }

    vec4 localPosition = skin * vec4(aPosition, 1.0);
    vec4 worldPosition = uModel * localPosition;

    vWorldPosition = worldPosition.xyz;
    vWorldNormal = mat3(transpose(inverse(uModel))) * mat3(skin) * aNormal;
    vTexCoord = aTexCoord;

    gl_Position = uPerspectiveProjection * uView * worldPosition;
}
