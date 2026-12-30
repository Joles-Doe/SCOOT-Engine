#version 450 core

in vec2 vTexCoord;

uniform sampler2D uTexture;
uniform vec4 uBaseColor;

out vec4 FragColor;

void main()
{
    FragColor = texture(uTexture, vTexCoord) * uBaseColor;
}