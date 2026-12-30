#include "AnimationTest.h"

#include <algorithm>
#include <cmath>
#include <SDL.h>

void AnimationTest::Start()
{
	rb = TryGetComponent<Rigidbody>();
	rn = TryGetComponent<Renderer>();
	in = TryGetComponent<Input>();

	rn->animationClip = "idle";
}

void AnimationTest::Update()
{
	if (in->KeyDown(SDL_SCANCODE_SPACE)) 
	{
		rn->animationClip = "dancing"; 
		rn->animationTimeSeconds = 0.0f;
	}
	if (in->KeyDown(SDL_SCANCODE_V)) rn->animationClip = "idle";
}
