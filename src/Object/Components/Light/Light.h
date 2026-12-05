#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

enum class LightType
{
    Point,
    Directional,
    Spot
};

struct Light : Component
{
    LightType type{ LightType::Point };

    bool castShadows{ true };

    glm::vec3 color{ 1.0f };
    float intensity{ 1.0f };
    float range{ 10.0f };

    float innerAngle{ 15.0f };
    float outerAngle{ 25.0f };
    glm::vec3 directionOffset{ 0.0f };
};
