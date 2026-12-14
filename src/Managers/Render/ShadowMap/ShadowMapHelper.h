#pragma once

#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

#include "ShadowMap.h"
#include "Object/Object.h"
#include "Object/Components/Light/Light.h"


/** @brief Creates a resource key for an object's shadow map. */
inline std::string ShadowMapKey(const Object* object)
{
    return "light_" + std::to_string(reinterpret_cast<std::uintptr_t>(object));
}

/** @brief Generates a bounded set of samples for PCF filtering. */
inline std::vector<glm::vec2> GeneratePcfSamples(int count)
{
    constexpr float goldenAngle = 2.39996323f; // golden ratio
    count = std::clamp(count, 1, 64);

    std::vector<glm::vec2> samples;
    samples.reserve(count);

    for (int i = 0; i < count; ++i)
    {
        const float fraction = (static_cast<float>(i) + 0.5f) / static_cast<float>(count);
        const float radius = std::sqrt(fraction);
        const float angle = static_cast<float>(i) * goldenAngle;

        samples.emplace_back(
            radius * std::cos(angle),
            radius * std::sin(angle)
        );
    }

    return samples;
}
