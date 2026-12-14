#pragma once

#include <SDL.h>
#include <cstring>
#include <memory>
#include <imgui_impl_sdl2.h>

#include "InputModule.h"

enum class PollResponse
{
	QUIT,
	CONTINUE
};

/** @brief Polls SDL events and updates the shared input module. */
class EventManager
{
public:
	/** @brief Creates the input module managed by this event service. */
	EventManager();
	/** @brief Releases the managed input module. */
	~EventManager();

	/** @brief Processes pending SDL events and refreshes keyboard and mouse states. */
	PollResponse PollEvents();

	/** @brief Gets the input module. */
	std::shared_ptr<InputModule> GetInputModule();
private:
	std::shared_ptr<InputModule> inputModule;
};
