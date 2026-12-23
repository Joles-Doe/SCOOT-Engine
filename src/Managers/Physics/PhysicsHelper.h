#pragma once

#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Object/Components/Transform/Transform.h"
#include "Object/Components/Rigidbody/Rigidbody.h"

/** @brief Builds the rotation and scale matrix for a transform. */
inline glm::mat3 GetLinearTransform(const Transform& transform)
{
    glm::mat4 rotation(1.0f);

    rotation = glm::rotate(
        rotation,
        glm::radians(transform.rotation.x),
        { 1, 0, 0 });

    rotation = glm::rotate(
        rotation,
        glm::radians(transform.rotation.y),
        { 0, 1, 0 });

    rotation = glm::rotate(
        rotation,
        glm::radians(transform.rotation.z),
        { 0, 0, 1 });

    glm::mat3 linear(rotation);

    linear[0] *= transform.scale.x;
    linear[1] *= transform.scale.y;
    linear[2] *= transform.scale.z;

    return linear;
}

/** @brief Computes a box's projected radius along an axis. */
inline float GetBoxProjection(const glm::vec3& axis, const glm::mat3& boxAxes, const glm::vec3& extents)
{
    return
        extents.x * glm::abs(glm::dot(axis, boxAxes[0])) +
        extents.y * glm::abs(glm::dot(axis, boxAxes[1])) +
        extents.z * glm::abs(glm::dot(axis, boxAxes[2]));
}

/** @brief Tests box overlap along a separating axis. */
inline bool CheckAxis(glm::vec3 axis, const glm::mat3& axesA, const glm::vec3& extentsA, const glm::mat3& axesB, const glm::vec3& extentsB, const glm::vec3& centerDifference, float& minimumOverlap, glm::vec3& normal)
{
    float lengthSquared = glm::dot(axis, axis);

    if (lengthSquared < 0.00000001f) return true;

    axis /= glm::sqrt(lengthSquared);

    float radiusA = GetBoxProjection(axis, axesA, extentsA);
    float radiusB = GetBoxProjection(axis, axesB, extentsB);
    float distance = glm::abs(glm::dot(centerDifference, axis));
    float overlap = radiusA + radiusB - distance;

    if (overlap < 0.0f) return false;

    if (minimumOverlap < 0.0f || overlap < minimumOverlap)
    {
        minimumOverlap = overlap;
        normal = axis;

        if (glm::dot(normal, centerDifference) < 0.0f) normal = -normal;
    }

    return true;
}

/** @brief Computes the inverse mass used in collision resolution. */
inline float GetInverseMass(const Rigidbody* body)
{
    if (!body || body->type != BodyType::Dynamic) return 0.0f;
    if (body->mass <= 0.0f) return 0.0f;

    return 1.0f / body->mass;
}

/** @brief Computes the inverse inertia tensor of a solid sphere. */
inline glm::mat3 GetSphereInverseInertia(float mass, float radius)
{
    if (mass <= 0.0f || radius <= 0.0f) return glm::mat3(0.0f);

    float inertia = (2.0f / 5.0f) * mass * radius * radius;

    return glm::mat3(1.0f / inertia);
}

/** @brief Computes the local inverse inertia tensor of a solid box. */
inline glm::mat3 GetBoxInverseInertia(float mass, const glm::vec3& halfExtents)
{
    if (mass <= 0.0f) return glm::mat3(0.0f);

    float x = halfExtents.x;
    float y = halfExtents.y;
    float z = halfExtents.z;

    glm::vec3 inertia = (mass / 3.0f) * glm::vec3(
        y * y + z * z,
        x * x + z * z,
        x * x + y * y
    );

    glm::mat3 inverseInertia(0.0f);
    if (inertia.x > 0.0f) inverseInertia[0][0] = 1.0f / inertia.x;
    if (inertia.y > 0.0f) inverseInertia[1][1] = 1.0f / inertia.y;
    if (inertia.z > 0.0f) inverseInertia[2][2] = 1.0f / inertia.z;

    return inverseInertia;
}

/** @brief Computes the linear velocity at a contact point. */
inline glm::vec3 GetContactVelocity(const Rigidbody* body, const glm::vec3& r)
{
    if (!body || body->type == BodyType::Static) return glm::vec3(0.0f);

    return body->velocity + glm::cross(body->angularVelocity, r);
}
