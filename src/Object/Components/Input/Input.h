#pragma once

#include <memory>
#include <utility>

#include "Object/Components/Base/Component.h"
#include "Managers/Event/InputModule.h"

/** @brief Component facade for querying keyboard and mouse state. */
class Input : public Component
{
public:
	/** @brief Creates an input component that reads from the supplied input module. */
	explicit Input(std::shared_ptr<InputModule> inputModule)
		: inputModule(std::move(inputModule))
	{}

	/** @brief Reports whether the specified key is currently down. */
	bool KeyDown(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyDown(key);
	}

	/** @brief Reports whether the specified key was released since the prior poll. */
	bool KeyUp(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyUp(key);
	}

	/** @brief Reports whether the specified key remained down across polls. */
	bool KeyHeld(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyHeld(key);
	}

	/** @brief Reports whether the specified key was pressed since the prior poll. */
	bool KeyPressed(SDL_Scancode key) const
	{
		return inputModule && inputModule->KeyPressed(key);
	}

	/** @brief Reports whether the specified mouse button is currently down. */
	bool MouseDown(Uint8 button) const
	{
		return inputModule && inputModule->MouseDown(button);
	}

	/** @brief Reports whether the specified mouse button was just pressed. */
	bool MousePressed(Uint8 button) const
	{
		return inputModule && inputModule->MousePressed(button);
	}

	/** @brief Reports whether the specified mouse button was just released. */
	bool MouseReleased(Uint8 button) const
	{
		return inputModule && inputModule->MouseReleased(button);
	}

	/** @brief Gets the current mouse position, or zero when no module is available. */
	glm::ivec2 MousePosition() const
	{
		return inputModule ? inputModule->MousePosition() : glm::ivec2{ 0, 0 };
	}

	/** @brief Gets the latest relative mouse movement, or zero without a module. */
	glm::ivec2 MouseDelta() const
	{
		return inputModule ? inputModule->MouseDelta() : glm::ivec2{ 0, 0 };
	}

private:
	std::shared_ptr<InputModule> inputModule;
};
