#include "AudioModule.h"

PlaybackId AudioModule::Play(const std::string& clipName, float volume, bool looping, bool isChunk)
{
    const PlaybackId id = nextId++;
    commands.emplace_back(PlayCommand{ id, clipName, volume, looping, isChunk });
    return id;
}

void AudioModule::Stop(PlaybackId id)
{
    commands.emplace_back(StopCommand{ id });
}

void AudioModule::SetVolume(PlaybackId id, float volume)
{
    commands.emplace_back(SetVolumeCommand{ id, volume });
}
