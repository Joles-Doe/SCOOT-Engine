#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <utility>

/** @brief Writes a shader compilation log to standard error. */
static void PrintShaderLog(GLuint shader, const char* stage);

/** @brief Class that owns a linked OpenGL program. */
class Shader
{
public:
	/** @brief Creates an empty shader wrapper with no OpenGL program. */
	Shader() = default;
	/** @brief Compiles and links a vertex and fragment shader from file paths. */
	Shader(std::string vertexPath, std::string fragmentPath);
	/** @brief Deletes the OpenGL program. */
	~Shader();

	/** @brief Copy construction is disabled because the OpenGL program is uniquely owned. */
	Shader(const Shader&) = delete;
	/** @brief Copy assignment is disabled because the OpenGL program is uniquely owned. */
	Shader& operator=(const Shader&) = delete;
	/** @brief Transfers program ownership from another shader. */
	Shader(Shader&& other) noexcept;
	/** @brief Releases the program and transfers ownership from another shader. */
	Shader& operator=(Shader&& other) noexcept;

	/** @brief Gets the OpenGL program ID. */
	GLuint ID();
	/** @brief Gets the names of uniforms active in the linked program. */
	std::vector<std::string>& GetUniformList();

	/** @brief Sets a matrix uniform. */
	void SetUniform(const std::string& name, const glm::mat4& value);
	/** @brief Sets a four-component vector uniform. */
	void SetUniform(const std::string& name, const glm::vec4& value);
	/** @brief Sets a three-component vector uniform. */
	void SetUniform(const std::string& name, const glm::vec3& value);
	/** @brief Sets a two-component vector uniform. */
	void SetUniform(const std::string& name, const glm::vec2& value);
	/** @brief Sets a floating-point uniform. */
	void SetUniform(const std::string& name, float value);
	/** @brief Sets an integer uniform. */
	void SetUniform(const std::string& name, int value);
private:
	GLuint id{};

	std::vector<std::string> uniforms;
};
