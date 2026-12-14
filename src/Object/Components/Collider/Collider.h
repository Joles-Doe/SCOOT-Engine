#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

/** @brief Sphere-shaped collider data expressed relative to it's object transform. */
struct SphereCollider : Component
{
    float radius = 0.5f;
    glm::vec3 offset{ 0.0f };
};

/** @brief Box collider data expressed by half extents relative to it's object transform. */
struct BoxCollider : Component
{
    glm::vec3 halfExtents{ 0.5f };
    glm::vec3 offset{ 0.0f };
};

/** @brief Capsule collider data expressed relative to it's object transform. */
struct CapsuleCollider : Component
{
    float radius = 0.5f;
    float halfHeight = 0.5f;
    glm::vec3 offset{ 0.0f };
};
