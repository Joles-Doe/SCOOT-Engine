#pragma once

#include <functional>

#include "Object/Components/Base/Component.h"

enum class UIMouseButton
{
	Left = 1,
	Right = 2,
	Middle = 3,
	Any = 4,
	ThumbOne = 5,
	ThumbTwo = 6
};

/** @brief Adds pointer callbacks routed by the HUD manager. */
struct UIInteractable : Component
{
	UIMouseButton mouseButton{ UIMouseButton::Any };
	std::function<void()> onClick;
	std::function<void()> onHover;
};
