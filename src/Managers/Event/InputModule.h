#pragma once

#include <SDL.h>
#include <cstring>
#include <glm/glm.hpp>

class EventManager;

class InputModule
{
public:
	bool KeyDown(SDL_Scancode key) const;
	bool KeyUp(SDL_Scancode key) const;
	bool KeyHeld(SDL_Scancode key) const;
	bool KeyPressed(SDL_Scancode key) const;
	bool MouseDown(Uint8 button) const;
	bool MousePressed(Uint8 button) const;
	bool MouseReleased(Uint8 button) const;
	glm::ivec2 MousePosition() const;
	glm::ivec2 MouseDelta() const;
private:
	Uint8 previousKeyboardState[SDL_NUM_SCANCODES]{ 0 };
	Uint8 currentKeyboardState[SDL_NUM_SCANCODES]{ 0 };
	Uint32 previousMouseButtons{ 0 };
	Uint32 currentMouseButtons{ 0 };
	glm::ivec2 mousePosition{ 0, 0 };
	glm::ivec2 mouseDelta{ 0, 0 };

	friend class EventManager;
};
