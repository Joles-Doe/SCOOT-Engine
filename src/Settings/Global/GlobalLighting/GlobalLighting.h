#pragma once

struct GlobalLight
{
    float shadowAngularRadius = 0.01f;
    int pcfSampleSize = 16;

    static GlobalLight& Get()
    {
        static GlobalLight settings;
        return settings;
    }
};
