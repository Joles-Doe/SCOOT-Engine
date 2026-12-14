#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

/** @brief Camera projection used to build the view projection matrix. */
enum class ProjectionMode { Perspective, Orthographic };

/** @brief Camera lens settings attached to a scene object. */
struct Camera : Component
{
    ProjectionMode projection = ProjectionMode::Perspective;
    float verticalFovDegrees = 45.0f;
    float nearClip = 0.1f;
    float farClip = 100.0f;
    float orthographicHeight = 10.0f;
};
