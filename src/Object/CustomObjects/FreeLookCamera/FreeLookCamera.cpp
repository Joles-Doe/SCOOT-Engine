#include "FreeLookCamera.h"

#include <algorithm>
#include <cmath>
#include <SDL.h>

void FreeLookCamera::Start()
{
	transformComponent = TryGetComponent<Transform>();
	transformComponent->position.z = 10.0f;

	timeComponent = TryGetComponent<Time>();
	inputComponent = TryGetComponent<Input>();
}

void FreeLookCamera::Update()
{
	if (!transformComponent || !inputComponent || !timeComponent) return;

	const bool shouldLook = inputComponent->MouseDown(SDL_BUTTON_RIGHT);
	if (shouldLook != mouseLookActive)
	{
		mouseLookActive = shouldLook;
		SDL_SetRelativeMouseMode(shouldLook ? SDL_TRUE : SDL_FALSE);
	}

	if (mouseLookActive)
	{
		const glm::ivec2 mouseDelta = inputComponent->MouseDelta();
		transformComponent->rotation.y -= static_cast<float>(mouseDelta.x) * mouseSensitivity;
		transformComponent->rotation.x = std::clamp(
			transformComponent->rotation.x - static_cast<float>(mouseDelta.y) * mouseSensitivity,
			-89.0f,
			89.0f);
	}

	const float deltaTime = timeComponent->DeltaTime();
	const float yaw = glm::radians(transformComponent->rotation.y);
	const glm::vec3 forward{ -std::sin(yaw), 0.0f, -std::cos(yaw) };
	const glm::vec3 right{ std::cos(yaw), 0.0f, -std::sin(yaw) };

	glm::vec3 movement{ 0.0f };
	if (inputComponent->KeyDown(SDL_SCANCODE_W)) movement += forward;
	if (inputComponent->KeyDown(SDL_SCANCODE_S)) movement -= forward;
	if (inputComponent->KeyDown(SDL_SCANCODE_D)) movement += right;
	if (inputComponent->KeyDown(SDL_SCANCODE_A)) movement -= right;
	if (inputComponent->KeyDown(SDL_SCANCODE_E)) movement.y += 1.0f;
	if (inputComponent->KeyDown(SDL_SCANCODE_Q)) movement.y -= 1.0f;

	if (glm::dot(movement, movement) > 0.0f) transformComponent->position += glm::normalize(movement) * movementSpeed * deltaTime;
}
