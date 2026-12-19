#pragma once

#include <memory>
#include <functional>
#include <stdexcept>
#include <unordered_map>
#include <vector>

#include "Managers/Camera/CameraManager.h"
#include "Managers/Time/TimeModule.h"
#include "Managers/Event/InputModule.h"

#include "Object/Object.h"
#include "Scene/SceneIDs.h"
#include "Scene/BaseScene/Scene.h"

#include "Scene/CustomScenes/VisualTestScene/VisualTestScene.h"
#include "Scene/CustomScenes/PerformanceTestScene/PerformanceTestScene.h"

/** @brief Callable that constructs a scene instance. */
using SceneFactory = std::function<std::unique_ptr<Scene>()>;

/** @brief Registers scenes and manages the currently active scene. */
class SceneManager
{
public:
	/** @brief Creates the built-in scene factories and loads the initial scene. */
	SceneManager(std::weak_ptr<CameraManager> cameraManager, std::shared_ptr<TimeModule> timeModule, std::shared_ptr<InputModule> inputModule);

	/** @brief Replaces the active scene with the scene identified by id. */
	void Load(SceneID id);

	/** @brief Gets the active scene's object list. */
	std::vector<std::shared_ptr<Object>>& GetObjects();

	/** @brief Calls Update() to all objects in the active scene. */
	void UpdateObjects();

	/** @brief Calls FixedUpdate() to all objects in the active scene. */
	void FixedUpdateObjects();

private:
	/** @brief Associates a scene identifier with its factory. */
	void Register(SceneID id, SceneFactory factory);

	std::unordered_map<SceneID, SceneFactory> factories;
	std::unique_ptr<Scene> currentScene;
};
