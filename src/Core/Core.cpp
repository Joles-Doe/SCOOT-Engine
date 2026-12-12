#include "Core.h"

Core::Core()
{
	sdlWindow = std::make_shared<Window>(1920, 1080, "SCOOT-Engine");

	timeManager = std::make_unique<TimeManager>();

	eventManager = std::make_unique<EventManager>();

	cameraManager = std::make_shared<CameraManager>();

	renderManager = std::make_unique<RenderManager>(sdlWindow, std::weak_ptr<CameraManager>{cameraManager});

	sceneManager = std::make_shared<SceneManager>(std::weak_ptr<CameraManager>{cameraManager}, timeManager->GetTimeModule(), eventManager->GetInputModule());

	// HUD Manager
	
	// Audio Manager

	//auto test = this->weak_from_this();
}

Core::~Core()
{

}

void Core::Update()
{
	timeManager->PreframeUpdate();

	PollResponse pollEvents = eventManager->PollEvents();
	if (pollEvents != PollResponse::CONTINUE)
	{
		// User has quit
		quit = true;
	}

	timeManager->ProcessAccumulator();
	while (timeManager->DoPhysicsUpdate())
	{
		// update physics
		timeManager->SubtractAccumulator();
	}

	sceneManager->UpdateObjects();

	//rendering
	renderManager->DrawObjects(sceneManager->GetObjects());

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL2_NewFrame();
	ImGui::NewFrame();
	DrawObjectEditor(std::weak_ptr<SceneManager>{sceneManager}, timeManager->AverageFPS());
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	sdlWindow->SwapWindow();

	// Going for an uncapped frame rate for the time being - subject to change
	//timeManager->PostframeUpdate();
}

bool Core::QuitProgram()
{
	return quit;
}
