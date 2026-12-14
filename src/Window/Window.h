#pragma once

#include <SDL.h>
#include <GL/glew.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_opengl3.h>

/** @brief Owns the SDL window, OpenGL context, and ImGui platform setup. */
class Window
{
public:
	/** @brief Creates a resizable OpenGL window and initializes its graphics context. */
	Window(int windowWidth, int windowHeight, const char* windowName);

	/** @brief Releases the window resources. */
	~Window();

	/** @brief Presents the completed frame. */
	void SwapWindow();

	/** @brief Gets the current window dimensions in pixels. */
	std::pair<int, int> GetSize();

private:
	SDL_Window* window{ nullptr };
	SDL_GLContext glContext{ nullptr };
};
