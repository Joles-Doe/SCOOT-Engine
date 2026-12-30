#include "HUDManager.h"

bool HUDManager::ContainsMouse(const Renderer2D& renderer, const Transform2D& transform, const glm::ivec2& mousePosition)
{
	const float dx = static_cast<float>(mousePosition.x) - transform.position.x;
	const float dy = static_cast<float>(mousePosition.y) - transform.position.y;

	const float angle = glm::radians(transform.rotation);
	const float cosine = glm::cos(angle);
	const float sine = glm::sin(angle);

	const float localX = cosine * dx + sine * dy;
	const float localY = -sine * dx + cosine * dy;

	const float halfWidth = glm::abs(renderer.localSize.x * transform.scale.x) * 0.5f;
	const float halfHeight = glm::abs(renderer.localSize.y * transform.scale.y) * 0.5f;

	return glm::abs(localX) <= halfWidth && glm::abs(localY) <= halfHeight;
}

bool HUDManager::MatchesButton(UIMouseButton requested, Uint8 actual)
{
	switch (requested)
	{
	case UIMouseButton::Left: return actual == SDL_BUTTON_LEFT;
	case UIMouseButton::Right: return actual == SDL_BUTTON_RIGHT;
	case UIMouseButton::Middle: return actual == SDL_BUTTON_MIDDLE;
	case UIMouseButton::Any: return true;
	case UIMouseButton::ThumbOne: return actual == SDL_BUTTON_X1;
	case UIMouseButton::ThumbTwo: return actual == SDL_BUTTON_X2;
	}

	return false;
}

Uint8 HUDManager::FindPressedButton(const InputModule& input)
{
	constexpr std::array<Uint8, 5> mouseButtons
	{
		SDL_BUTTON_LEFT,
		SDL_BUTTON_RIGHT,
		SDL_BUTTON_MIDDLE,
		SDL_BUTTON_X1,
		SDL_BUTTON_X2
	};

	for (const Uint8 button : mouseButtons)
	{
		if (input.MousePressed(button)) return button;
	}

	return 0;
}

void HUDManager::ProcessInput(const std::vector<std::shared_ptr<Object>>& objects, InputModule& input)
{
	std::vector<HUDInputTarget> targets;
	targets.reserve(objects.size());

	for (const auto& object : objects)
	{
		if (!object) continue;

		auto* renderer = object->TryGetComponent<Renderer2D>();
		auto* transform = object->TryGetComponent<Transform2D>();
		if (!renderer || !renderer->isActive || !transform || !transform->isActive) continue;

		targets.push_back({ object, renderer, transform });
	}

	std::stable_sort(
		targets.begin(),
		targets.end(),
		[](const HUDInputTarget& left, const HUDInputTarget& right)
		{
			return left.renderer->drawOrder < right.renderer->drawOrder;
		});

	const bool mouseReleased = mouseCaptured && input.MouseReleased(capturedMouseButton);
	if (mouseCaptured)
	{
		input.SetMouseConsumed(true);

		if (mouseReleased)
		{
			mouseCaptured = false;
			capturedMouseButton = 0;
		}

		return;
	}

	const glm::ivec2 mousePosition = input.MousePosition();
	const Uint8 pressedButton = FindPressedButton(input);

	if (pressedButton != 0)
	{
		for (auto target = targets.rbegin(); target != targets.rend(); ++target)
		{
			if (!ContainsMouse(*target->renderer, *target->transform, mousePosition)) continue;

			mouseCaptured = true;
			capturedMouseButton = pressedButton;
			input.SetMouseConsumed(true);

			auto* interactable = target->object->TryGetComponent<UIInteractable>();
			if (interactable && interactable->isActive && MatchesButton(interactable->mouseButton, pressedButton))
			{
				if (interactable->onClick) interactable->onClick();
			}

			if (!target->renderer->inputPassthrough) return;
		}

		return;
	}

	for (auto target = targets.rbegin(); target != targets.rend(); ++target)
	{
		if (!ContainsMouse(*target->renderer, *target->transform, mousePosition)) continue;

		auto* interactable = target->object->TryGetComponent<UIInteractable>();
		if (interactable && interactable->isActive)
		{
			if (interactable->onHover) interactable->onHover();
		}

		if (!target->renderer->inputPassthrough) break;
	}
}
