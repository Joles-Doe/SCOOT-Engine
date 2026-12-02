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

class EventManager
{
public:
	EventManager();
	~EventManager();

	PollResponse PollEvents();

	std::shared_ptr<InputModule> GetInputModule();
private:
	std::shared_ptr<InputModule> inputModule;
};
