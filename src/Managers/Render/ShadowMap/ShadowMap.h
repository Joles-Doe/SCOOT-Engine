#pragma once

#include <GL/glew.h>
#include <stdexcept>
#include <utility>

/** @brief Class that owns a framebuffer and depth texture used for shadow rendering. */
class ShadowMap
{
public:
    /** @brief Creates an empty shadow map wrapper with no OpenGL objects. */
    ShadowMap() = default;
	/** @brief Creates a shadow framebuffer with a depth cube texture of the given size. */
    ShadowMap(int size);
	/** @brief Releases the framebuffer and depth texture. */
    ~ShadowMap();

	/** @brief Copy construction is disabled because OpenGL handles are uniquely owned. */
    ShadowMap(const ShadowMap&) = delete;
	/** @brief Copy assignment is disabled because OpenGL handles are uniquely owned. */
    ShadowMap& operator=(const ShadowMap&) = delete;

	/** @brief Transfers framebuffer and texture ownership. */
    ShadowMap(ShadowMap&& other) noexcept;
	/** @brief Releases this map and transfers handles from another map. */
    ShadowMap& operator=(ShadowMap&& other) noexcept;

	/** @brief Gets the shadow framebuffer identifier. */
    GLuint Framebuffer() const;
	/** @brief Gets the depth texture identifier. */
    GLuint Texture() const;

	/** @brief Attaches one cube-map face to the framebuffer's depth attachment. */
    void AttachCubeFace(int face);

private:
	/** @brief Deletes owned OpenGL objects and resets their handles. */
    void Release();

    GLuint framebuffer{};
    GLuint depthTexture{};
};
