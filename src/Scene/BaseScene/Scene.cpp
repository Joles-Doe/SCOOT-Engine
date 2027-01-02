#include "Scene.h"

Scene::Scene(std::weak_ptr<CameraManager> cameraManager, std::shared_ptr<TimeModule> timeModule, std::shared_ptr<InputModule> inputModule, std::shared_ptr<AudioModule> audioModule)
	: camera(std::move(cameraManager)), time(std::move(timeModule)), input(std::move(inputModule)), audio(std::move(audioModule))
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
