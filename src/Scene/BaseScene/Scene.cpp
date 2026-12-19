#include "Scene.h"

Scene::Scene(std::weak_ptr<CameraManager> cameraManager, std::shared_ptr<TimeModule> timeModule, std::shared_ptr<InputModule> inputModule)
	: camera(std::move(cameraManager)), time(std::move(timeModule)), input(std::move(inputModule))
{}

std::vector<std::shared_ptr<Object>>& Scene::GetObjects()
{
    return objectList;
}

void Scene::UpdateObjects()
{
	for (const auto& object : objectList)
	{
		if (object) object->Update();
	}
}

void Scene::FixedUpdateObjects()
{
	for (const auto& object : objectList)
	{
		if (object) object->FixedUpdate();
	}
}
