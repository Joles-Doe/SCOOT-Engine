#pragma once

#include "Object/Object.h"

class BouncyBallTest : public Object
{
public:
	using Object::Object;

	void Start() override;

	void OnCollisionEnter(const std::shared_ptr<Object>& other, const CollisionInfo& info) override;

	void OnCollisionExit(const std::shared_ptr<Object>& other, const CollisionInfo& info) override;

private:
	Rigidbody* rb;
	Renderer* rn;
};
