#include "TestScene.h"

#include <memory>

#include "Object/CustomObjects/TestObject/TestObject.h"
#include "Object/CustomObjects/FreeLookCamera/FreeLookCamera.h"

void TestScene::Start()
{
	auto cam = std::make_shared<FreeLookCamera>();
	cam->AddComponent<Transform>();
	cam->AddComponent<Camera>();
	cam->AddComponent<Time>(time);
	cam->AddComponent<Input>(input);
	objectList.push_back(cam);
	cam->Start();
	camera.lock()->ActiveCamera(cam->TryGetComponent<Camera>());

	auto box = std::make_shared<Object>();
	box->AddComponent<Transform>();
	box->AddComponent<Renderer>("cube", "default");
	objectList.push_back(box);
	box->Start();
	box->TryGetComponent<Transform>()->scale = { 30.0f, 30.0f, 30.0f };
	box->TryGetComponent<Renderer>()->baseColor = { 0.5f, 0.5f, 0.5f };
	box->TryGetComponent<Renderer>()->useFaceCulling = false;
	box->TryGetComponent<Renderer>()->affectedByLighting = false;

	auto baseplate = std::make_shared<Object>();
	baseplate->AddComponent<Transform>();
	baseplate->AddComponent<Renderer>("cube", "default");
	objectList.push_back(baseplate);
	baseplate->Start();

	baseplate->TryGetComponent<Transform>()->position.y = -3.230f;
	baseplate->TryGetComponent<Transform>()->scale = { 50.0f, 1.0f, 50.0f };


	auto curuthers = std::make_shared<TestObject>();
	curuthers->AddComponent<Transform>();
	curuthers->AddComponent<Renderer>("curuthers", "curuthers");
	curuthers->AddComponent<Time>(time);
	curuthers->AddComponent<Input>(input);
	objectList.push_back(curuthers);
	curuthers->Start();

	auto teapot = std::make_shared<Object>();
	teapot->AddComponent<Transform>();
	teapot->AddComponent<Renderer>("teapot", "test");
	teapot->AddComponent<Light>();
	objectList.push_back(teapot);
	teapot->TryGetComponent<Transform>()->position = { -2.0f, 2.0f, 0.0f };
}
