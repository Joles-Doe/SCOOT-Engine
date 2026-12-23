#include "Object.h"

Object::Object()
{}

void Object::Start()
{
}

void Object::Update()
{
}

void Object::FixedUpdate()
{
}

void Object::OnCollisionEnter(const std::shared_ptr<Object>& other, const CollisionInfo& info)
{
}

void Object::OnCollisionStay(const std::shared_ptr<Object>& other, const CollisionInfo& info)
{
}

void Object::OnCollisionExit(const std::shared_ptr<Object>& other, const CollisionInfo& info)
{
}
