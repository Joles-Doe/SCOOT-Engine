#pragma once

#include <GL/glew.h>
#include <stdexcept>
#include <utility>

enum class ShadowMapType
{
    Directional2D,
    Spot2D,
    PointCube
};

class ShadowMap
{
public:
    ShadowMap() = default;
    ShadowMap(ShadowMapType type, int size);
    ~ShadowMap();

    ShadowMap(const ShadowMap&) = delete;
    ShadowMap& operator=(const ShadowMap&) = delete;

    ShadowMap(ShadowMap&& other) noexcept;
    ShadowMap& operator=(ShadowMap&& other) noexcept;

    GLuint Framebuffer() const;
    GLuint Texture() const;
    ShadowMapType Type() const;

    void AttachCubeFace(int face);

private:
    void Release();

    ShadowMapType type{ ShadowMapType::Directional2D };
    GLuint framebuffer{};
    GLuint depthTexture{};
};