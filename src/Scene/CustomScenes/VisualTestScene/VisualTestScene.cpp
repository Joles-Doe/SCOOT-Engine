#include "VisualTestScene.h"

#include <memory>

#include "Object/CustomObjects/TestObject/TestObject.h"
#include "Object/CustomObjects/FreeLookCamera/FreeLookCamera.h"

void VisualTestScene::Start()
{
	auto cam = std::make_shared<FreeLookCamera>();
	cam->AddComponent<Transform>();
	cam->AddComponent<Camera>();
	cam->AddComponent<Time>(time);
	cam->AddComponent<Input>(input);
	objectList.push_back(cam);
	cam->Start();
	cam->TryGetComponent<Transform>()->position = { 8.817f, 4.034f, -3.257f };
	cam->TryGetComponent<Transform>()->rotation = { -4.6f, 106.41f, 0.0f };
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
	baseplate->TryGetComponent<Transform>()->position = { 0.0f, -7.2f, 0.0f };
	baseplate->TryGetComponent<Transform>()->scale = { 10.0f, 0.5f, 10.0f };

	auto counter1 = std::make_shared<Object>();
	counter1->AddComponent<Transform>();
	counter1->AddComponent<Renderer>("cube", "default");
	objectList.push_back(counter1);
	counter1->Start();
	counter1->TryGetComponent<Transform>()->position = { 2.78f, 0.649f, 0.07f };
	counter1->TryGetComponent<Transform>()->scale = { 2.60f, 1.0f, 9.89f };

	auto counter2 = std::make_shared<Object>();
	counter2->AddComponent<Transform>();
	counter2->AddComponent<Renderer>("cube", "default");
	objectList.push_back(counter2);
	counter2->Start();
	counter2->TryGetComponent<Transform>()->position = { -4.071, 0.649f, -6.630f };
	counter2->TryGetComponent<Transform>()->scale = { 5.709f, 1.0f, 3.153f };

	auto counter3 = std::make_shared<Object>();
	counter3->AddComponent<Transform>();
	counter3->AddComponent<Renderer>("cube", "default");
	objectList.push_back(counter3);
	counter3->Start();
	counter3->TryGetComponent<Transform>()->position = { -11.301f, 1.0f, 0.0f };
	counter3->TryGetComponent<Transform>()->scale = { 2.6f, 14.417f, 17.219f };

	auto can = std::make_shared<Object>();
	can->AddComponent<Transform>();
	can->AddComponent<Renderer>("can", "default");
	objectList.push_back(can);
	can->Start();
	can->TryGetComponent<Transform>()->position = { 2.91f, 2.460f, -0.75f };
	can->TryGetComponent<Transform>()->scale = { 0.75f, 0.75f, 0.75f };
	can->TryGetComponent<Renderer>()->useFaceCulling = false;

	auto light = std::make_shared<Object>();
	light->AddComponent<Transform>();
	light->AddComponent<Renderer>("cube", "default");
	light->AddComponent<Light>();
	objectList.push_back(light);
	light->Start();
	light->TryGetComponent<Transform>()->position = { 5.6f, 2.77f, -1.11f };
	light->TryGetComponent<Transform>()->scale = { 0.2f, 0.2f, 0.2f };
	light->TryGetComponent<Renderer>()->affectedByLighting = false;
	light->TryGetComponent<Light>()->range = 100.0f;
}
