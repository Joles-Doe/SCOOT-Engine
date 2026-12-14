#pragma once

/** @brief Stores process-wide lighting and shadow filtering settings. */
struct GlobalLight
{
    float shadowAngularRadius = 0.01f;
    int blockerSampleCount = 16;
    int filterSampleCount = 16;
    bool useShadowPCSS = true;
    float maxFilterAnglePCSS = 0.25f;

    static GlobalLight& Get()
    {
        static GlobalLight settings;
        return settings;
    }
};
