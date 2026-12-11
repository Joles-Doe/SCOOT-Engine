#include "ShadowMap.h"

ShadowMap::ShadowMap(int size)
{
    glGenFramebuffers(1, &framebuffer);
    glGenTextures(1, &depthTexture);

    const GLenum target = GL_TEXTURE_CUBE_MAP;

    glBindTexture(target, depthTexture);

    for (int face = 0; face < 6; ++face)
    {
        glTexImage2D(
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + face,
            0,
            GL_DEPTH_COMPONENT24,
            size, size,
            0,
            GL_DEPTH_COMPONENT,
            GL_FLOAT,
            nullptr
        );
    }

    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_DEPTH_ATTACHMENT,
        GL_TEXTURE_CUBE_MAP_POSITIVE_X,
        depthTexture,
        0
    );

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // for a cubemap, reattach each face during rendering; the constructor's
    // initial face attachment just gives the framebuffer a valid attachment
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) throw std::runtime_error("Shadow map framebuffer is incomplete");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(target, 0);
}

ShadowMap::~ShadowMap()
{
    Release();
}

ShadowMap::ShadowMap(ShadowMap&& other) noexcept
	: framebuffer(std::exchange(other.framebuffer, 0)),
	  depthTexture(std::exchange(other.depthTexture, 0))
{
}

ShadowMap& ShadowMap::operator=(ShadowMap&& other) noexcept
{
	if (this != &other)
	{
		Release();
		framebuffer = std::exchange(other.framebuffer, 0);
		depthTexture = std::exchange(other.depthTexture, 0);
	}

	return *this;
}

GLuint ShadowMap::Framebuffer() const
{
    return framebuffer;
}

GLuint ShadowMap::Texture() const
{
    return depthTexture;
}

void ShadowMap::AttachCubeFace(int face)
{
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_DEPTH_ATTACHMENT,
        GL_TEXTURE_CUBE_MAP_POSITIVE_X + face,
        depthTexture,
        0
    );

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) throw std::runtime_error("Point shadow framebuffer is incomplete");
}

void ShadowMap::Release()
{
    if (depthTexture) glDeleteTextures(1, &depthTexture);
    if (framebuffer) glDeleteFramebuffers(1, &framebuffer);
    depthTexture = 0;
    framebuffer = 0;
}
