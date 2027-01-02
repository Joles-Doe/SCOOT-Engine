#include "TestScene.h"

#include <memory>

#include "Object/CustomObjects/FreeLookCamera/FreeLookCamera.h"
#include "Object/CustomObjects/BouncyBallTest/BouncyBallTest.h"
#include "Object/CustomObjects/AnimationTest/AnimationTest.h"

void TestScene::Start()
{
	auto cam = std::make_shared<FreeLookCamera>();
	cam->AddComponent<Transform>();
	cam->AddComponent<Camera>();
	cam->AddComponent<Time>(time);
	cam->AddComponent<Input>(input);
	objectList.push_back(cam);
	cam->Start();
	cam->TryGetComponent<Transform>()->position = { -24.84f, 7.88f, 12.48f };
	cam->TryGetComponent<Transform>()->rotation = { -11.9f, -63.8f, 0.0f };
	camera.lock()->ActiveCamera(cam->TryGetComponent<Camera>());

	auto light = std::make_shared<Object>();
	light->AddComponent<Transform>().position = { 0.0f, 20.0f, 0.0f };
	light->AddComponent<Renderer>("cube", "default");
	auto& lightComp = light->AddComponent<Light>();
	lightComp.intensity = 5.0f;
	lightComp.range = 100.0f;
	objectList.push_back(light);
	light->Start();

	auto floor = std::make_shared<Object>();
	floor->AddComponent<Transform>().position = { 0.0f, -1.0f, 0.0f };
	floor->TryGetComponent<Transform>()->scale = { 20.0f, 1.0f, 20.0f };
	floor->AddComponent<Renderer>("cube", "default");
	floor->AddComponent<BoxCollider>().halfExtents = { 1.0f, 1.0f, 1.0f };
	floor->AddComponent<Rigidbody>().type = BodyType::Static;
	objectList.push_back(floor);
	floor->Start();

	auto box = std::make_shared<Object>();
	box->AddComponent<Transform>().position = { 0.0f, 5.0f, 0.0f };
	box->AddComponent<Renderer>("cube", "default");
	box->AddComponent<BoxCollider>().halfExtents = glm::vec3(1.0f);
	box->AddComponent<Rigidbody>().type = BodyType::Dynamic;
	objectList.push_back(box);
	box->Start();

	box->TryGetComponent<Rigidbody>()->velocity = { -10.0f, 0.0f, 0.0f };
	box->TryGetComponent<Rigidbody>()->angularVelocity = { -10.0f, 0.0f, 0.0f };
	box->TryGetComponent<Rigidbody>()->mass = 5.0f;

	auto ball = std::make_shared<Object>();
	ball->AddComponent<Transform>().position = { 5.0f, 5.0f, 0.0f };
	ball->TryGetComponent<Transform>()->scale = { 0.5f, 0.5f, 0.5f };
	ball->AddComponent<Renderer>("sphere", "test");
	ball->AddComponent<SphereCollider>().radius = 1.0f;
	ball->AddComponent<Rigidbody>().type = BodyType::Dynamic;
	objectList.push_back(ball);
	ball->Start();

	ball->TryGetComponent<Rigidbody>()->velocity = { -10.0f, 0.0f, 0.0f };
	ball->TryGetComponent<Rigidbody>()->angularVelocity = { -20.0f, 0.0f, 0.0f };
	ball->TryGetComponent<Rigidbody>()->mass = 5.0f;

	/*ball = std::make_shared<Object>();
	ball->AddComponent<Transform>().position = { -10.0f, 20.0f, 0.0f };
	ball->TryGetComponent<Transform>()->scale = { 1.5f, 1.5f, 1.5f };
	ball->AddComponent<Renderer>("sphere", "default");
	ball->AddComponent<SphereCollider>().radius = 1.0f;
	ball->AddComponent<Rigidbody>().type = BodyType::Dynamic;
	objectList.push_back(ball);
	ball->Start();*/

	ball = std::make_shared<BouncyBallTest>();
	ball->AddComponent<Transform>().position = { -10.0f, 20.0f, 0.0f };
	ball->TryGetComponent<Transform>()->scale = { 1.5f, 1.5f, 1.5f };
	ball->AddComponent<Renderer>("sphere", "default");
	ball->AddComponent<SphereCollider>().radius = 1.0f;
	ball->AddComponent<Rigidbody>().type = BodyType::Dynamic;
	objectList.push_back(ball);
	ball->Start();

	auto anim = std::make_shared<AnimationTest>();
	anim->AddComponent<Transform>().position = { 5.0f, 2.0f, 2.0f };
	anim->TryGetComponent<Transform>()->scale = { 0.05f, 0.05f, 0.05f };
	anim->AddComponent<Renderer>("animtest", "test");
	anim->AddComponent<Input>(input);
	anim->AddComponent<Time>(time);
	objectList.push_back(anim);
	anim->Start();

	auto hud = std::make_shared<Object>();
	std::weak_ptr<Object> weakHud = hud;
	hud->AddComponent<Transform2D>().position = glm::vec2(300.0f, 300.0f);
	hud->AddComponent<Renderer2D>("fallguy", glm::vec2(400.0f, 400.0f));
	hud->TryGetComponent<Renderer2D>()->baseColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	hud->AddComponent<Audio>(audio, "chunkTest");
	// lord forgive my messy code skills
	hud->AddComponent<UIInteractable>().onHover = [weakHud]()
		{
			if (auto object = weakHud.lock())
			{
				if (auto* renderer = object->TryGetComponent<Renderer2D>())
				{
					renderer->baseColor = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
				}
			}
		};
	hud->TryGetComponent<UIInteractable>()->onClick = [weakHud]()
		{
			if (auto object = weakHud.lock())
			{
				if (auto* audio = object->TryGetComponent<Audio>())
				{
					audio->Play();
				}
			}
		};
	objectList.push_back(hud);
	hud->Start();

	auto musicTest = std::make_shared<Object>();
	musicTest->AddComponent<Transform>();
	musicTest->AddComponent<Audio>(audio, "musicTest", false).Play(true);
	objectList.push_back(musicTest);
	musicTest->Start();

}
