#pragma once

#include <SDL.h>
#include <memory>

#include "TimeModule.h"

/** @brief Measures frame time and tracks fixed-step physics timing. */
class TimeManager
{
public:
	/** @brief Creates the timing service and initializes its counters. */
	TimeManager();
	/** @brief Releases timing resources. */
	~TimeManager();

	/** @brief Gets the timing module. */
	std::shared_ptr<TimeModule> GetTimeModule();

	/** @brief Samples elapsed time at the beginning of a frame. */
	void PreframeUpdate();

	/** @brief Adds the current frame duration to the fixed-step accumulator. */
	void ProcessAccumulator();

	/** @brief Consumes one fixed-step interval from the accumulator. */
	void SubtractAccumulator();

	/** @brief Reports whether another fixed-step physics update is due. */
	bool DoPhysicsUpdate();

	/** @brief Gets the current averaged frames per second value. */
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
