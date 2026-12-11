#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

struct Light : Component
{
    glm::vec3 color{ 1.0f };
    float intensity{ 1.0f };
    float range{ 10.0f };
    bool castShadows{ true };
};
