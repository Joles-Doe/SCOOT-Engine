#pragma once

#include <SDL.h>
#include <memory>

#include "TimeModule.h"

class TimeManager
{
public:
	TimeManager();
	~TimeManager();

	std::shared_ptr<TimeModule> GetTimeModule();

	void PreframeUpdate();
	void ProcessAccumulator();
	void SubtractAccumulator();

	bool DoPhysicsUpdate();

	float AverageFPS() const { return averageFps; }
private:
	std::shared_ptr<TimeModule> timeModule;

	double accumulator{ 0 };
	double fixedDeltaTimeCap{ 1.0 / 60.0 };
	double maxFrameTime{ 0.25 };

	Uint64 performanceFrequency{ 0 };
	Uint64 previousCounter{ 0 };
	double currentDeltaTime{ 0 };

	//todo - maybe implement an alpha for physics? (accumulator / fixedDeltaTimeCap)

	double rawDeltaTime{ 0 };
	double fpsElapsed{ 0 };
	unsigned int fpsFrameCount{ 0 };
	float averageFps{ 0 };
};
