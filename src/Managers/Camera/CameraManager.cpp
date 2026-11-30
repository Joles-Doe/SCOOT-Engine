#include "CameraManager.h"

std::weak_ptr<Object> CameraManager::ActiveCamera()
{
	return activeCamera->Parent();
}

void CameraManager::ActiveCamera(Camera* cam)
{
	activeCamera = cam;
}
