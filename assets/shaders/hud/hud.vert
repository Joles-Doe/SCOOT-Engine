#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;

uniform mat4 uOrthographicProjection;
uniform mat4 uModel;
uniform vec4 uUvRect;

out vec2 vTexCoord;

void main()
{
    vTexCoord = mix(uUvRect.xy, uUvRect.zw, aTexCoord);
    gl_Position = uOrthographicProjection * uModel * vec4(aPosition, 1.0);
}