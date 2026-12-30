#include "InputModule.h"

bool InputModule::KeyDown(SDL_Scancode key) const
{
    return currentKeyboardState[key];
}

bool InputModule::KeyUp(SDL_Scancode key) const
{
    return !currentKeyboardState[key] && previousKeyboardState[key];
}

bool InputModule::KeyHeld(SDL_Scancode key) const
{
    return currentKeyboardState[key] && previousKeyboardState[key];
}

bool InputModule::KeyPressed(SDL_Scancode key) const
{
    return currentKeyboardState[key] && !previousKeyboardState[key];
}

bool InputModule::MouseDown(Uint8 button) const
{
    return mouseConsumed ? false : (currentMouseButtons & SDL_BUTTON(button)) != 0;
}

bool InputModule::MousePressed(Uint8 button) const
{
    Uint32 buttonMask = SDL_BUTTON(button);
    return mouseConsumed ? false : (currentMouseButtons & buttonMask) != 0 && (previousMouseButtons & buttonMask) == 0;
}

bool InputModule::MouseReleased(Uint8 button) const
{
    Uint32 buttonMask = SDL_BUTTON(button);
    return mouseConsumed ? false : (currentMouseButtons & buttonMask) == 0 && (previousMouseButtons & buttonMask) != 0;
}

glm::ivec2 InputModule::MousePosition() const
{
    return mousePosition;
}

glm::ivec2 InputModule::MouseDelta() const
{
    return mouseConsumed ? glm::ivec2(0, 0) : mouseDelta;
}

bool InputModule::MouseConsumed() const
{
	return mouseConsumed;
}

void InputModule::SetMouseConsumed(bool consumed)
{
	mouseConsumed = consumed;
}

void InputModule::ResetMouseConsumption()
{
	mouseConsumed = false;
}
