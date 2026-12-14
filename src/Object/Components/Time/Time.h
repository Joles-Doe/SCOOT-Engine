#pragma once

#include <memory>
#include <utility>

#include "Object/Components/Base/Component.h"
#include "Managers/Time/TimeModule.h"

/** @brief Component facade for frame and fixed-step timing values. */
class Time : public Component
{
public:
	/** @brief Creates a time component backed by the supplied timing module. */
	explicit Time(std::shared_ptr<TimeModule> timeModule)
		: timeModule(std::move(timeModule))
	{}

	/** @brief Gets frame duration in seconds, or zero without a timing module. */
	float DeltaTime() const
	{
		return timeModule ? timeModule->DeltaTime() : 0.0f;
	}

	/** @brief Gets fixed-step duration in seconds, or zero without a timing module. */
	float FixedDeltaTime() const
	{
		return timeModule ? timeModule->FixedDeltaTime() : 0.0f;
	}

private:
	std::shared_ptr<TimeModule> timeModule;
};
