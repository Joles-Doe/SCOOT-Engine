#include "TimeManager.h"

TimeManager::TimeManager()
{
	timeModule = std::make_shared<TimeModule>();

	performanceFrequency = SDL_GetPerformanceFrequency();
	previousCounter = SDL_GetPerformanceCounter();

	timeModule->SetFixedDeltaTime(fixedDeltaTimeCap);
}

TimeManager::~TimeManager()
{
	timeModule.reset();
}

std::shared_ptr<TimeModule> TimeManager::GetTimeModule()
{
	return timeModule;
}

void TimeManager::PreframeUpdate()
{
    const Uint64 currentCounter = SDL_GetPerformanceCounter();

    rawDeltaTime = static_cast<double>(currentCounter - previousCounter) / static_cast<double>(performanceFrequency);

    currentDeltaTime = std::min(rawDeltaTime, maxFrameTime);

    fpsElapsed += rawDeltaTime;
    ++fpsFrameCount;

    if (fpsElapsed >= 1.0)
    {
        averageFps = static_cast<float>(fpsFrameCount / fpsElapsed);
        fpsElapsed = 0;
        fpsFrameCount = 0;
    }

    previousCounter = currentCounter;
    timeModule->SetDeltaTime(currentDeltaTime);
}

void TimeManager::ProcessAccumulator()
{
	accumulator += currentDeltaTime;
}

void TimeManager::SubtractAccumulator()
{
	accumulator -= fixedDeltaTimeCap;
}

bool TimeManager::DoPhysicsUpdate()
{
	return accumulator >= fixedDeltaTimeCap;
}
