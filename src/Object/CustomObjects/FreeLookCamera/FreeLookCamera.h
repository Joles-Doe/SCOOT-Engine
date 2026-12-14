#pragma once

#include "Object/Object.h"

/** @brief Object that moves and looks around using keyboard and mouse input. */
class FreeLookCamera : public Object
{
public:
	using Object::Object;

	/** @brief Caches the camera object's control components. */
	void Start() override;
	/** @brief Applies movement and mouse-look input for the current frame. */
	void Update() override;

private:
	Time* timeComponent;
	Input* inputComponent;

	Transform* transformComponent;

	float movementSpeed{ 5.0f };
	float mouseSensitivity{ 0.1f };
	bool mouseLookActive{ false };
};
