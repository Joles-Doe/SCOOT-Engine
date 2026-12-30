#include "EventManager.h"

EventManager::EventManager()
{
    inputModule = std::make_shared<InputModule>();
}

EventManager::~EventManager()
{
    inputModule.reset();
}

PollResponse EventManager::PollEvents()
{
	inputModule->ResetMouseConsumption();

    std::memcpy(inputModule->previousKeyboardState, inputModule->currentKeyboardState, sizeof(inputModule->currentKeyboardState));
    
    inputModule->previousMouseButtons = inputModule->currentMouseButtons;
    inputModule->mouseDelta = { 0, 0 };

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        ImGui_ImplSDL2_ProcessEvent(&event);

        switch (event.type)
        {
        case SDL_QUIT:
            // Early return if event is program quit
            return PollResponse::QUIT;
        case SDL_MOUSEMOTION:
            inputModule->mouseDelta.x += event.motion.xrel;
            inputModule->mouseDelta.y += event.motion.yrel;
            break;
        }
    }

    const Uint8* state = SDL_GetKeyboardState(nullptr);
    std::memcpy(inputModule->currentKeyboardState, state, sizeof(inputModule->currentKeyboardState));

    int mouseX;
    int mouseY;
    inputModule->currentMouseButtons = SDL_GetMouseState(&mouseX, &mouseY);
    inputModule->mousePosition = glm::ivec2(mouseX, mouseY);

    return PollResponse::CONTINUE;
}

std::shared_ptr<InputModule> EventManager::GetInputModule()
{
    return inputModule;
}
