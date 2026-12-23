#pragma once

#include <glm/glm.hpp>
#include "Object/Components/Base/Component.h"

/** @brief Rigidbody type used to define acting physics. */
enum class BodyType { Static, Dynamic, Kinematic};

/** @brief Physics settings attached to a gameobject. */
struct Rigidbody : Component
{
    BodyType type = BodyType::Dynamic;

    float mass = 1.0f;
    glm::vec3 velocity{ 0.0f };
    glm::vec3 angularVelocity{ 0.0f };
    glm::vec3 accumulatedForce{ 0.0f };

    float linearDamping = 0.0f;
    float angularDamping = 0.05f;
    float gravityScale = 1.0f;

    /** @brief Accumulates a world-space force for the next physics step. */
    void AddForce(const glm::vec3& force)
    {
        if (!isActive || type != BodyType::Dynamic) return;

        accumulatedForce += force;
    }

    /** @brief Applies an instantaneous linear impulse in world space. */
    void AddImpulse(const glm::vec3& impulse)
    {
        if (!isActive || type != BodyType::Dynamic || mass <= 0.0f) return;

        velocity += impulse / mass;
    }
};
