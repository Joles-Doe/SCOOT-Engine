#include "PerformanceTestScene.h"

#include "Object/CustomObjects/TestObject/TestObject.h"
#include "Object/CustomObjects/FreeLookCamera/FreeLookCamera.h"

void PerformanceTestScene::Start()
{
	auto cam = std::make_shared<FreeLookCamera>();
	cam->AddComponent<Transform>();
	cam->AddComponent<Camera>();
	cam->AddComponent<Time>(time);
	cam->AddComponent<Input>(input);
	objectList.push_back(cam);
	cam->Start();
	camera.lock()->ActiveCamera(cam->TryGetComponent<Camera>());

    constexpr int count = 20;
    constexpr int columns = 5;
    constexpr float spacing = 20.0f;
    for (int i = 0; i < count; ++i)
    {
        const int row = i / columns;
        const int column = i % columns;
        const float x = column * spacing;
        const float z = row * spacing;

        auto baseplate = std::make_shared<Object>();
        baseplate->AddComponent<Transform>();
        baseplate->AddComponent<Renderer>("cube", "default");
        objectList.push_back(baseplate);
        baseplate->Start();
        baseplate->TryGetComponent<Transform>()->position = {
            x,
            -3.230f,
            z
        };
        baseplate->TryGetComponent<Transform>()->scale = {
            spacing * 0.5f,
            1.0f,
            spacing * 0.5f
        };

        auto curuthers = std::make_shared<Object>();
        curuthers->AddComponent<Transform>();
        curuthers->AddComponent<Renderer>("curuthers", "curuthers");
        curuthers->AddComponent<Time>(time);
        curuthers->AddComponent<Input>(input);
        objectList.push_back(curuthers);
        curuthers->Start();
        curuthers->TryGetComponent<Transform>()->position = { x, 0.0f, z };

        auto teapot = std::make_shared<Object>();
        teapot->AddComponent<Transform>();
        teapot->AddComponent<Renderer>("teapot", "test");
        teapot->AddComponent<Light>();
        objectList.push_back(teapot);
        teapot->TryGetComponent<Transform>()->position = { x + 2.0f, 2.0f, z };
    }
}
