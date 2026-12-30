#pragma once

#include <SDL.h>
#include <cstring>
#include <glm/glm.hpp>

class EventManager;

/** @brief Stores keyboard and mouse snapshots collected by the event manager. */
class InputModule
{
public:
	/** @brief Reports whether a key is currently down. */
	bool KeyDown(SDL_Scancode key) const;

	/** @brief Reports whether a key was released since the previous poll. */
	bool KeyUp(SDL_Scancode key) const;

	/** @brief Reports whether a key is down in both the current and previous polls. */
	bool KeyHeld(SDL_Scancode key) const;

	/** @brief Reports whether a key was pressed since the previous poll. */
	bool KeyPressed(SDL_Scancode key) const;

	/** @brief Reports whether a mouse button is currently down. */
	bool MouseDown(Uint8 button) const;

	/** @brief Reports whether a mouse button was pressed since the previous poll. */
	bool MousePressed(Uint8 button) const;

	/** @brief Reports whether a mouse button was released since the previous poll. */
	bool MouseReleased(Uint8 button) const;

	/** @brief Gets the current mouse position in window coordinates. */
	glm::ivec2 MousePosition() const;

	/** @brief Gets the relative mouse movement from the latest poll. */
	glm::ivec2 MouseDelta() const;

	/** @brief Reports whether mouse input is consumed for gameplay this frame. */
	bool MouseConsumed() const;

	/** @brief Sets whether mouse input is consumed for gameplay this frame. */
	void SetMouseConsumed(bool consumed);

	/** @brief Clears mouse consumption before routing the next frame's input. */
	void ResetMouseConsumption();

private:
	Uint8 previousKeyboardState[SDL_NUM_SCANCODES]{ 0 };
	Uint8 currentKeyboardState[SDL_NUM_SCANCODES]{ 0 };
	Uint32 previousMouseButtons{ 0 };
	Uint32 currentMouseButtons{ 0 };
	glm::ivec2 mousePosition{ 0, 0 };
	glm::ivec2 mouseDelta{ 0, 0 };
	bool mouseConsumed{ false };

	friend class EventManager;
};
