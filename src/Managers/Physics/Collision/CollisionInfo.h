#pragma once

#include <glm/glm.hpp>

struct CollisionInfo
{
    bool collided{ false };
    bool hasContactPoint{ false };

    glm::vec3 normal{ 0.0f };
    glm::vec3 point{ 0.0f };

    float penetrationDepth{ 0.0f };
};