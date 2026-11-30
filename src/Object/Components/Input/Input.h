#pragma once

#include <memory>
#include <utility>

#include "Object/Components/Base/Component.h"
#include "Managers/Event/InputModule.h"

class Input : public Component
{
public:
	explicit Input(std::shared_ptr<InputModule> inputModule)
		: inputModule(std::move(inputModule))
	{}

	bool KeyDown(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyDown(key);
	}

	bool KeyUp(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyUp(key);
	}

	bool KeyHeld(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyHeld(key);
	}

	bool KeyPressed(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyPressed(key);
	}

	bool MouseDown(Uint8 button) const
	{
		return inputModule && inputModule->MouseDown(button);
	}

	bool MousePressed(Uint8 button) const
	{
		return inputModule && inputModule->MousePressed(button);
	}

	bool MouseReleased(Uint8 button) const
	{
		return inputModule && inputModule->MouseReleased(button);
	}

	glm::ivec2 MousePosition() const
	{
		return inputModule ? inputModule->MousePosition() : glm::ivec2{ 0, 0 };
	}

	glm::ivec2 MouseDelta() const
	{
		return inputModule ? inputModule->MouseDelta() : glm::ivec2{ 0, 0 };
	}

private:
	std::shared_ptr<InputModule> inputModule;
};
