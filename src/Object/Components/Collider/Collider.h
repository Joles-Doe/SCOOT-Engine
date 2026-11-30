#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

struct SphereCollider : Component
{
    float radius = 0.5f;
    glm::vec3 offset{ 0.0f };
};

struct BoxCollider : Component
{
    glm::vec3 halfExtents{ 0.5f };
    glm::vec3 offset{ 0.0f };
};

struct CapsuleCollider : Component
{
    float radius = 0.5f;
    float halfHeight = 0.5f;
    glm::vec3 offset{ 0.0f };
};
