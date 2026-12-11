#pragma once

#include <GL/glew.h>
#include <stdexcept>
#include <utility>

class ShadowMap
{
public:
    ShadowMap() = default;
    ShadowMap(int size);
    ~ShadowMap();

    ShadowMap(const ShadowMap&) = delete;
    ShadowMap& operator=(const ShadowMap&) = delete;

    ShadowMap(ShadowMap&& other) noexcept;
    ShadowMap& operator=(ShadowMap&& other) noexcept;

    GLuint Framebuffer() const;
    GLuint Texture() const;

    void AttachCubeFace(int face);

private:
    void Release();

    GLuint framebuffer{};
    GLuint depthTexture{};
};