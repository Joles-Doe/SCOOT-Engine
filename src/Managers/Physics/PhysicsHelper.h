#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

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