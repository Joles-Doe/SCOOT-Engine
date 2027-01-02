#pragma once

#include <memory>

#include "Window/Window.h"
#include "Managers/Time/TimeManager.h"
#include "Managers/Time/TimeModule.h"
#include "Managers/Event/EventManager.h"
#include "Managers/Event/InputModule.h"
#include "Managers/Render/RenderManager.h"
#include "Scene/SceneManager/SceneManager.h"
#include "Managers/Camera/CameraManager.h"
#include "Managers/Physics/PhysicsManager.h"
#include "Managers/HUD/HUDManager.h"
#include "Managers/Audio/AudioManager.h"

#include "Editor/ObjectEditor.h"

/** @brief Coordinates engine services and advances the main frame loop. */
class Core
{
public:
	/** @brief Creates and connects the engine's runtime services. */
	Core();

	/** @brief Releases engine services. */
	~Core();

	/** @brief Advances one frame - updates input, scene and rendering. */
	void Update();

	/** @brief Reports whether the application should exit. */
	bool QuitProgram();
private:
	bool quit{ false };

	std::shared_ptr<Window> sdlWindow;
	
	std::unique_ptr<TimeManager> timeManager;
	std::unique_ptr<EventManager> eventManager;
	std::unique_ptr<RenderManager> renderManager;
	std::shared_ptr<SceneManager> sceneManager;
	std::shared_ptr<CameraManager> cameraManager;
	std::unique_ptr<PhysicsManager> physicsManager;
	std::unique_ptr<HUDManager> hudManager;
	std::unique_ptr<AudioManager> audioManager;
};
