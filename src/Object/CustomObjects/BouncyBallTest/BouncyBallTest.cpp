#include "BouncyBallTest.h"

#include <algorithm>
#include <cmath>
#include <SDL.h>

void BouncyBallTest::Start()
{
	rb = TryGetComponent<Rigidbody>();
	rn = TryGetComponent<Renderer>();
}

void BouncyBallTest::OnCollisionEnter(const std::shared_ptr<Object>& other, const CollisionInfo& info)
{
	rb->AddImpulse(glm::vec3(0.0f, (std::rand() % 5) + 0.5f, 0.0f));
}

void BouncyBallTest::OnCollisionExit(const std::shared_ptr<Object>& other, const CollisionInfo& info)
{
	double ran1 = static_cast<double>(std::rand()) / RAND_MAX;
	double ran2 = static_cast<double>(std::rand()) / RAND_MAX;
	double ran3 = static_cast<double>(std::rand()) / RAND_MAX;

	rn->baseColor = glm::vec3(ran1, ran2, ran3);
}
