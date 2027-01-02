#pragma once

#include <SDL_mixer.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <glm/common.hpp>
#include <stdexcept>
#include <vector>

#include "Settings/Global/GlobalSound/GlobalSound.h"

#include "AudioClip/AudioClip.h"
#include "AudioModule.h"
#include "Commands/AudioCommands.h"

/** @brief Loads audio clips and processes playback commands through SDL_mixer. */
class AudioManager
{
public:
    /** @brief Initializes SDL_mixer codecs, audio output, and playback channels. */
    AudioManager();

    /** @brief Stops playback and releases cached clips and SDL_mixer resources. */
    ~AudioManager();

    /** @brief Gets the module used by components to queue audio commands. */
    std::shared_ptr<AudioModule> GetAudioModule();

    /** @brief Processes queued commands and removes completed playback records. */
    void UpdateAudio();

private:
    /** @brief Dispatches a queued command to its command-specific handler. */
    void Process(const AudioCommand& command);

    /** @brief Loads and starts a clip as a chunk or music stream. */
    void Process(const PlayCommand& command);

    /** @brief Stops the playback associated with an ID. */
    void Process(const StopCommand& command);

    /** @brief Changes the volume of the playback associated with an ID. */
    void Process(const SetVolumeCommand& command);

    std::shared_ptr<AudioModule> audioModule;

    std::unordered_map<std::string, AudioClip> soundStore;

    std::unordered_map<PlaybackId, int> activeChannels;

    PlaybackId activeMusic;
};
