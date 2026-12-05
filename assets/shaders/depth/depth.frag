#version 450 core

uniform int uPointDepth;
uniform vec3 uLightPosition;
uniform float uFarPlane;

in vec3 vWorldPosition;

void main()
{
    if (uPointDepth != 0) gl_FragDepth = length(vWorldPosition - uLightPosition) / uFarPlane;
}
