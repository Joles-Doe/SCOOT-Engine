#pragma once

#include "Object/Object.h"

class FreeLookCamera : public Object
{
public:
	using Object::Object;

	void Start() override;
	void Update() override;

private:
	Time* timeComponent;
	Input* inputComponent;

	Transform* transformComponent;

	float movementSpeed{ 5.0f };
	float mouseSensitivity{ 0.1f };
	bool mouseLookActive{ false };
};
