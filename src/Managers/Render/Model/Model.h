#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <utility>
#include "AnimationHelper.h"

/** @brief Owns imported model geometry, skeletal animation data, and OpenGL buffers. */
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

	/** @brief Reports whether the model has a skeletal bone palette. */
	bool HasBones() const;

	/** @brief Builds the model-space bone transforms for an animation pose. */
	std::vector<glm::mat4> BuildBonePalette(const std::string& clipName, float timeSeconds, bool looping) const;

	/** @brief Binds the model's vertex array for drawing. */
	void Bind() const;

private:
	std::string modelName;

	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;
	std::unordered_map<std::string, BoneInfo> bones;
	std::vector<std::string> boneNamesById;
	std::unordered_map<std::string, AnimationClip> clips;
	NodeData rootNode;
	glm::mat4 inverseRoot{ 1.0f };

	GLuint vao = 0;
	GLuint vbo = 0;
	GLuint ebo = 0;

	/** @brief Imports geometry from the model file at the supplied path. */
	void LoadModel(const std::string& path);

	/** @brief Imports validated animation clips from the model's animations folder. */
	void LoadAnimationFiles(const std::filesystem::path& modelPath);

	/** @brief Uploads the imported geometry into OpenGL buffers. */
	void SetupMesh();
};
