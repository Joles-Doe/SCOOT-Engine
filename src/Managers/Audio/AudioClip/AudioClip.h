#pragma once

#include <SDL_mixer.h>

#include <memory>
#include <string>
#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>
#include <stdexcept>
#include <utility>
#include <vector>

/** @brief Owns a SDL_mixer representation of an audio asset. */
class AudioClip
{
public:
	explicit AudioClip(std::string name);

	AudioClip(const AudioClip&) = delete;
	AudioClip& operator=(const AudioClip&) = delete;
	AudioClip(AudioClip&&) noexcept = default;
	AudioClip& operator=(AudioClip&&) noexcept = default;

	/** @brief Loads the clip into memory - chunks can be played alongside one another. */
	Mix_Chunk* LoadChunk();

	/** @brief Loads the clip by constantly streaming into memory - only one music clip can be played at a time. */
	Mix_Music* LoadMusic();

	const std::string& GetName() const noexcept;

private:
	struct ChunkDeleter
	{
		void operator()(Mix_Chunk* chunk) const noexcept;
	};

	struct MusicDeleter
	{
		void operator()(Mix_Music* music) const noexcept;
	};

	using ChunkPtr = std::unique_ptr<Mix_Chunk, ChunkDeleter>;
	using MusicPtr = std::unique_ptr<Mix_Music, MusicDeleter>;

	std::string ResolvePath() const;

	std::string name;
	ChunkPtr chunk;
	MusicPtr music;
};
