#pragma once

struct GlobalSound
{
	float masterVolume = 0.5f;

    static GlobalSound& Get()
    {
        static GlobalSound settings;
        return settings;
    }
};