#include "AudioManager.h"

AudioManager::AudioManager() : audioModule(std::make_shared<AudioModule>()), activeMusic(0)
{
    constexpr int requiredCodecs = MIX_INIT_OGG | MIX_INIT_MP3;
    const int initializedCodecs = Mix_Init(requiredCodecs);

    if ((initializedCodecs & requiredCodecs) != requiredCodecs)
    {
        const std::string error = Mix_GetError();
        Mix_Quit();
        throw std::runtime_error("Required audio codecs unavailable: " + error);
    }

    if (Mix_OpenAudio(48000, AUDIO_S16SYS, 2, 2048) != 0)
    {
        const std::string error = Mix_GetError();
        Mix_Quit();
        throw std::runtime_error("Could not open audio device: " + error);
    }

    Mix_AllocateChannels(32);
}

AudioManager::~AudioManager()
{
    Mix_HaltChannel(-1);
    Mix_HaltMusic();

    activeChannels.clear();
    activeMusic = 0;
    soundStore.clear();

    Mix_CloseAudio();
    Mix_Quit();
}

std::shared_ptr<AudioModule> AudioManager::GetAudioModule()
{
    return audioModule;
}

void AudioManager::UpdateAudio()
{
    std::vector<AudioCommand> pendingCommands;
    pendingCommands.swap(audioModule->commands);

    for (const AudioCommand& command : pendingCommands)
    {
        Process(command);
    }

    for (auto it = activeChannels.begin(); it != activeChannels.end();)
    {
        if (Mix_Playing(it->second) == 0)
        {
            it = activeChannels.erase(it);
        }
        else
        {
            ++it;
        }
    }

    if (activeMusic != 0 && Mix_PlayingMusic() == 0)
    {
        activeMusic = 0;
    }
}

void AudioManager::Process(const AudioCommand& command)
{
    std::visit([this](const auto& action)
    {
        this->Process(action);
    }, command);
}

void AudioManager::Process(const PlayCommand& action)
{
    auto& clip = soundStore.try_emplace(action.clipName, action.clipName).first->second;

    const int loops = action.looping ? -1 : 0;
    const float localVolume = glm::clamp(action.volume, 0.0f, 1.0f);
    const float masterVolume = glm::clamp(GlobalSound::Get().masterVolume, 0.0f, 1.0f);
    const int volume = static_cast<int>(localVolume * masterVolume * MIX_MAX_VOLUME);

    if (action.isChunk)
    {
        const int channel = Mix_PlayChannel(-1, clip.LoadChunk(), loops);
        if (channel == -1)
        {
            throw std::runtime_error(
                "Failed to play audio chunk: " + std::string(Mix_GetError())
            );
        }

        Mix_Volume(channel, volume);

        for (auto it = activeChannels.begin(); it != activeChannels.end();)
        {
            if (it->second == channel)
            {
                it = activeChannels.erase(it);
            }
            else
            {
                ++it;
            }
        }

        activeChannels[action.id] = channel;
        return;
    }

    if (Mix_PlayMusic(clip.LoadMusic(), loops) == -1)
    {
        throw std::runtime_error(
            "Failed to play audio music: " + std::string(Mix_GetError())
        );
    }

    Mix_VolumeMusic(volume);
    activeMusic = action.id;
}

void AudioManager::Process(const StopCommand& action)
{
    const auto channel = activeChannels.find(action.id);
    if (channel != activeChannels.end())
    {
        Mix_HaltChannel(channel->second);
        activeChannels.erase(channel);
    }

    if (activeMusic == action.id)
    {
        Mix_HaltMusic();
        activeMusic = 0;
    }
}

void AudioManager::Process(const SetVolumeCommand& action)
{
    const float localVolume = glm::clamp(action.volume, 0.0f, 1.0f);
    const float masterVolume = glm::clamp(GlobalSound::Get().masterVolume, 0.0f, 1.0f);
    const int volume = static_cast<int>(localVolume * masterVolume * MIX_MAX_VOLUME);

    const auto channel = activeChannels.find(action.id);
    if (channel != activeChannels.end())
    {
        Mix_Volume(channel->second, volume);
    }

    if (activeMusic == action.id)
    {
        Mix_VolumeMusic(volume);
    }
}
