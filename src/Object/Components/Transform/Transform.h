#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

/** @brief Stores an object's position, Euler rotation, and scale. */
struct Transform : Component
{
	/** @brief Initializes position and rotation to zero and scale to one. */
	Transform() : position(glm::vec3(0.0f)), rotation(glm::vec3(0.0f)), scale(glm::vec3(1.0f)) {}
	glm::vec3 position;
	glm::vec3 rotation;
	glm::vec3 scale;
};

/** @brief 2D variation used by HUD elements. Stores position, degree rotation, and scale */
struct Transform2D : Component
{
	/** @brief Initializes position and rotation to zero and scale to one. */
	Transform2D() : position(glm::vec2(0.0f)), rotation(0.0f), scale(glm::vec2(1.0f)) {}
	glm::vec2 position;  
	float rotation;
	glm::vec2 scale;
};
