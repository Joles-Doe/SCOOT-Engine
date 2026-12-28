#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;
layout(location = 3) in ivec4 aBoneIds;
layout(location = 4) in vec4 aBoneWeights;

out vec2 vTextureCoord;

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

    gl_Position = uPerspectiveProjection * uView * uModel * skin * vec4(aPosition, 1.0);
	vTextureCoord = aTexCoord;
}
