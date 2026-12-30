#pragma once

#include <memory>
#include <vector>
#include <algorithm>
#include <array>
#include <cmath>

#include "Managers/Event/InputModule.h"
#include "Object/Object.h"

struct HUDInputTarget
{
	std::shared_ptr<Object> object;
	Renderer2D* renderer{};
	Transform2D* transform{};
};

class HUDManager
{
public:
	void ProcessInput(const std::vector<std::shared_ptr<Object>>& objects, InputModule& input);

private:
	static bool ContainsMouse(const Renderer2D& renderer, const Transform2D& transform, const glm::ivec2& mousePosition);
	static bool MatchesButton(UIMouseButton requested, Uint8 actual);
	static Uint8 FindPressedButton(const InputModule& input);

	bool mouseCaptured{ false };
	Uint8 capturedMouseButton{};
};
