#pragma once

#include <vector>

#include "Commands/AudioCommands.h"

class AudioManager;

class AudioModule
{
public:
    PlaybackId Play(const std::string& clipName, float volume = 1.0f, bool looping = false, bool isChunk = true);

    void Stop(PlaybackId id);

    void SetVolume(PlaybackId id, float volume);

private:
    PlaybackId nextId{ 1 };
    std::vector<AudioCommand> commands;

    friend class AudioManager;
};
