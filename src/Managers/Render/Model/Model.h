#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <utility>

struct Vertex
{
	glm::vec3 position{ 0.0f };
	glm::vec2 texCoord{ 0.0f };
	glm::vec3 normal{ 0.0f };
};

/** @brief Class that owns it's imported model geometry and OpenGL mesh buffers. */
class Model
{
public:
	/** @brief Loads a named model asset. */
	Model(const std::string& name);
	/** @brief Releases the OpenGL buffers. */
	~Model();

	/** @brief Copy construction is disabled because the OpenGL buffers are uniquely owned. */
	Model(const Model&) = delete;
	/** @brief Copy assignment is disabled because the OpenGL buffers are uniquely owned. */
	Model& operator=(const Model&) = delete;
	/** @brief Transfers ownership from another model. */
	Model(Model&& other) noexcept;
	/** @brief Releases current mesh data and takes ownership from another model. */
	Model& operator=(Model&& other) noexcept;

	/** @brief Gets the number of loaded vertices. */
	std::size_t GetVertexCount() const;
	/** @brief Gets the number of indices used to draw the loaded geometry. */
	std::size_t GetIndexCount() const;
	/** @brief Binds the model's vertex array for drawing. */
	void Bind() const;

private:
	std::string modelName;

	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;

	GLuint vao = 0;
	GLuint vbo = 0;
	GLuint ebo = 0;

	/** @brief Imports geometry from the model file at the supplied path. */
	void LoadModel(const std::string& path);
	/** @brief Uploads the imported geometry into OpenGL buffers. */
	void SetupMesh();
};
