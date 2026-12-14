#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <stb_image.h>
#include <filesystem>
#include <string>
#include <stdexcept>
#include <vector>
#include <utility>

/** @brief Class that owns an image texture uploaded to an OpenGL texture object. */
class Texture
{
public:
	/** @brief Loads the named texture asset. */
	Texture(const std::string& name);
	/** @brief Releases the OpenGL texture object. */
	~Texture();

	/** @brief Copy construction is disabled because the OpenGL handle is uniquely owned. */
	Texture(const Texture&) = delete;
	/** @brief Copy assignment is disabled because the OpenGL handle is uniquely owned. */
	Texture& operator=(const Texture&) = delete;

	/** @brief Transfers texture ownership from another instance. */
	Texture(Texture&& other) noexcept;
	/** @brief Releases this texture and transfers ownership from another instance. */
	Texture& operator=(Texture&& other) noexcept;

	/** @brief Binds the texture to the current OpenGL texture unit. */
	void Bind() const;

private:
	/** @brief Loads image pixels from a file path. */
	void Load(const std::string& path);
	/** @brief Creates and configures the OpenGL texture from loaded pixels. */
	void Setup();

	GLuint id{};

	std::string textureName;
	std::vector<unsigned char> data;
	glm::ivec2 size{ 0 };
};
