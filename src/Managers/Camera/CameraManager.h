#pragma once

#include "Object/Object.h"
#include <memory>

#include "Object/Components/Camera/Camera.h"

/** @brief Tracks the camera component currently used to view the scene. */
class CameraManager : public std::enable_shared_from_this<CameraManager>
{
public:
    /** @brief Gets the object that owns the active camera. */
    std::weak_ptr<Object> ActiveCamera();
    /** @brief Sets the active camera component. */
    void ActiveCamera(Camera* cam);

private:
    Camera* activeCamera;
};
