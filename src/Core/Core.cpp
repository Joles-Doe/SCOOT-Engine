#include "Core.h"

Core::Core()
{
	sdlWindow = std::make_shared<Window>(1920, 1080, "SCOOT-Engine");

	timeManager = std::make_unique<TimeManager>();

	eventManager = std::make_unique<EventManager>();

	cameraManager = std::make_shared<CameraManager>();

	renderManager = std::make_unique<RenderManager>(sdlWindow, std::weak_ptr<CameraManager>{cameraManager});

	audioManager = std::make_unique<AudioManager>();

	sceneManager = std::make_shared<SceneManager>(std::weak_ptr<CameraManager>{cameraManager}, timeManager->GetTimeModule(), eventManager->GetInputModule(), audioManager->GetAudioModule());

	physicsManager = std::make_unique<PhysicsManager>();

	hudManager = std::make_unique<HUDManager>();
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

	hudManager->ProcessInput(sceneManager->GetObjects(), *eventManager->GetInputModule());

	sceneManager->UpdateObjects();

	timeManager->ProcessAccumulator();
	while (timeManager->DoPhysicsUpdate())
	{
		sceneManager->FixedUpdateObjects();
		physicsManager->IntegrateRigidbodies(sceneManager->GetObjects(), timeManager->GetTimeModule()->FixedDeltaTime());
		physicsManager->ResolveCollisions(sceneManager->GetObjects());
		timeManager->SubtractAccumulator();
	}

	audioManager->UpdateAudio();

	renderManager->DrawObjects(sceneManager->GetObjects(), timeManager->GetTimeModule()->DeltaTime());
	renderManager->DrawObjects2D(sceneManager->GetObjects());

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
