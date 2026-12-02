#version 450 core

uniform sampler2D uTexture;
uniform vec3 uBaseColor;

in vec2 vTextureCoord;

out vec4 oFragColor;

void main()
{
	vec4 tex = texture(uTexture, vTextureCoord);
	tex.rgb *= uBaseColor;
	oFragColor = tex;
}
