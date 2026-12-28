#pragma once

#include "Object/Object.h"

class AnimationTest : public Object
{
public:
	using Object::Object;

	void Start() override;

	void Update() override;

private:
	Rigidbody* rb;
	Renderer* rn;
	Input* in;
};
