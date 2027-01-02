#pragma once

#include <cstdint>
#include <string>
#include <variant>

using PlaybackId = std::uint64_t;

struct PlayCommand
{
    PlaybackId id;
    std::string clipName;
    float volume;
    bool looping;
    bool isChunk{ true };
};

struct StopCommand
{
    PlaybackId id;
};

struct SetVolumeCommand
{
    PlaybackId id;
    float volume;
};

using AudioCommand = std::variant<
    PlayCommand,
    StopCommand,
    SetVolumeCommand
>;
