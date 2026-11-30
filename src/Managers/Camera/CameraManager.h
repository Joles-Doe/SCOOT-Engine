#pragma once

#include "Object/Object.h"
#include <memory>

#include "Object/Components/Camera/Camera.h"

class CameraManager : public std::enable_shared_from_this<CameraManager>
{
public:
    std::weak_ptr<Object> ActiveCamera();
    void ActiveCamera(Camera* cam);

private:
    Camera* activeCamera;
};

/*
Realistically, I'd like my cameras to maintain the same infrastructure as objects. For that, best to make a "camera" a component.


My only issue here is that I'd like an overarching "camera manager" which knows about the cameras.

Alternatively, work on a priority system. The Camera with the lowest priority is displayed.


CameraManager exists

Camera Component exists:
enum class ProjectionMode { Perspective, Orthographic };

struct Camera
{
    ProjectionMode projection = ProjectionMode::Perspective;
    float verticalFovDegrees = 45.0f;
    float nearClip = 0.1f;
    float farClip = 100.0f;
    float orthographicHeight = 10.0f;
};

Scene is created, with a CameraManagerMODULE passed on constructor



*/