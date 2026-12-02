#pragma once

#include <SDL.h>
#include <GL/glew.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_opengl3.h>

class Window
{
public:
	Window(int windowWidth, int windowHeight, const char* windowName);
	~Window();

	void SwapWindow();

	std::pair<int, int> GetSize();

private:
	SDL_Window* window{ nullptr };
	SDL_GLContext glContext{ nullptr };
};
