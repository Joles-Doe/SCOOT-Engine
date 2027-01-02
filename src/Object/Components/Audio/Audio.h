#pragma once

#include <memory>
#include <string>
#include <utility>

#include "Object/Components/Base/Component.h"
#include "Managers/Audio/AudioModule.h"
#include "Managers/Audio/Commands/AudioCommands.h"

class Audio : public Component
{
public:
    Audio(std::shared_ptr<AudioModule> module, std::string clipName, bool isChunk = true)
        : module(std::move(module)), clipName(std::move(clipName)), isChunk(isChunk) {}

    PlaybackId Play(bool looping = false)
    {
        return module->Play(clipName, volume, looping, isChunk);
    }

    void Stop(PlaybackId id)
    {
        module->Stop(id);
    }

    void SetVolume(PlaybackId id, float value)
    {
        module->SetVolume(id, value);
    }

    void SetVolume(float value) { volume = value; }

private:
    std::shared_ptr<AudioModule> module;
    std::string clipName;
    bool isChunk;
    float volume{ 1.0f };
};
