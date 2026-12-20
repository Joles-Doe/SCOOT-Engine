#pragma once

#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Object/Components/Transform/Transform.h"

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

inline float GetBoxProjection(const glm::vec3& axis, const glm::mat3& boxAxes, const glm::vec3& extents)
{
    return
        extents.x * glm::abs(glm::dot(axis, boxAxes[0])) +
        extents.y * glm::abs(glm::dot(axis, boxAxes[1])) +
        extents.z * glm::abs(glm::dot(axis, boxAxes[2]));
}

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
