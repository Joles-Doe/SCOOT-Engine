#pragma once

#include <memory>
#include <vector>
#include <utility>

#include "Managers/Camera/CameraManager.h"
#include "Managers/Time/TimeModule.h"
#include "Managers/Event/InputModule.h"
#include "Managers/Audio/AudioModule.h"
#include "Object/Object.h"

/** @brief Base class for scenes that own and update objects. */
class Scene
{
public:
	/** @brief Initializes a scene with shared engine services. */
	Scene(std::weak_ptr<CameraManager> cameraManager, std::shared_ptr<TimeModule> timeModule, std::shared_ptr<InputModule> inputModule, std::shared_ptr<AudioModule> audioModule);

	/** @brief Creates and initializes the scene's contents. */
	virtual void Start() = 0;

	/** @brief Gets the objects owned by this scene. */
	std::vector<std::shared_ptr<Object>>& GetObjects();

	/** @brief Calls Update on each non-null object in the scene. */
	void UpdateObjects();

	/** @brief Calls FixedUpdate on each non-null object in the scene. */
	void FixedUpdateObjects();
protected:
	std::weak_ptr<CameraManager> camera;
	std::shared_ptr<TimeModule> time;
	std::shared_ptr<InputModule> input;
	std::shared_ptr<AudioModule> audio;

	std::vector<std::shared_ptr<Object>> objectList;
};
