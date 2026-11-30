#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

enum class ProjectionMode { Perspective, Orthographic };

struct Camera : Component
{
    ProjectionMode projection = ProjectionMode::Perspective;
    float verticalFovDegrees = 45.0f;
    float nearClip = 0.1f;
    float farClip = 100.0f;
    float orthographicHeight = 10.0f;
};