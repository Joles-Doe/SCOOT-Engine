#pragma once

#include <cstdint>
#include <string>

#include "ShadowMap.h"
#include "Object/Object.h"
#include "Object/Components/Light/Light.h"

inline ShadowMapType ToShadowMapType(LightType type)
{
    switch (type)
    {
    case LightType::Directional: 
        return ShadowMapType::Directional2D;
    case LightType::Spot:
        return ShadowMapType::Spot2D;
    case LightType::Point:
        return ShadowMapType::PointCube;
    }

    throw std::runtime_error("Unknown light type");
}

inline std::string ShadowMapKey(const Object* object)
{
    return "light_" + std::to_string(reinterpret_cast<std::uintptr_t>(object));
}