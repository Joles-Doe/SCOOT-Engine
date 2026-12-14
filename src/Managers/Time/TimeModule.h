#pragma once

#include <SDL.h>

class TimeManager;

/** @brief Exposes frame and fixed-step timing values. */
class TimeModule
{
public:
	/** @brief Gets the current Deltatime. */
	float DeltaTime();

	/** @brief Gets the fixed Deltatime, often used for physics. */
	float FixedDeltaTime();

private:
	/** @brief Updates Deltatime. */
	void SetDeltaTime(double incomingDeltaTime);

	/** @brief Updates fixed Deltatime. */
	void SetFixedDeltaTime(double incomingFixedDeltaTime);

	double deltaTime{ 0 };
	double fixedDeltaTime{ 0 };

	friend class TimeManager;
};
