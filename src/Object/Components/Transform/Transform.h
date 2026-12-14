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
