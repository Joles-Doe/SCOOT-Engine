#include "AudioClip.h"

const std::array<const char*, 3> SupportedExtensions{
	".wav",
	".ogg",
	".mp3"
};

std::string Lowercase(std::string value)
{
	std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character)
	{
		return static_cast<char>(std::tolower(character));
	});

	return value;
}

bool IsSupportedExtension(const std::filesystem::path& path)
{
	const std::string extension = Lowercase(path.extension().string());
	return std::any_of(SupportedExtensions.begin(), SupportedExtensions.end(),
		[&extension](const char* supportedExtension)
		{
			return extension == supportedExtension;
		});
}

AudioClip::AudioClip(std::string name) : name(std::move(name))
{
	if (this->name.empty())
	{
		throw std::invalid_argument("Audio clip name cannot be empty");
	}
}

Mix_Chunk* AudioClip::LoadChunk()
{
	if (!chunk)
	{
		const std::string path = ResolvePath();
		Mix_Chunk* loadedChunk = Mix_LoadWAV(path.c_str());
		if (!loadedChunk)
		{
			throw std::runtime_error(
				"Failed to load audio clip '" + name + "' as a chunk: " + Mix_GetError()
			);
		}

		chunk.reset(loadedChunk);
	}

	return chunk.get();
}

Mix_Music* AudioClip::LoadMusic()
{
	if (!music)
	{
		const std::string path = ResolvePath();
		Mix_Music* loadedMusic = Mix_LoadMUS(path.c_str());
		if (!loadedMusic)
		{
			throw std::runtime_error(
				"Failed to load audio clip '" + name + "' as music: " + Mix_GetError()
			);
		}

		music.reset(loadedMusic);
	}

	return music.get();
}

const std::string& AudioClip::GetName() const noexcept
{
	return name;
}

std::string AudioClip::ResolvePath() const
{
	const std::filesystem::path requestedPath(name);
	const std::filesystem::path audioDirectory("assets/audio");
	std::vector<std::filesystem::path> candidates;

	if (requestedPath.has_extension())
	{
		if (!IsSupportedExtension(requestedPath))
		{
			throw std::runtime_error("Unsupported audio file type for clip '" + name + "'");
		}

		candidates.push_back(audioDirectory / requestedPath);
	}
	else
	{
		const std::string baseName = requestedPath.filename().string();
		if (baseName.empty())
		{
			throw std::runtime_error("Invalid audio clip name: " + name);
		}

		for (const char* extension : SupportedExtensions)
		{
			candidates.push_back(audioDirectory / requestedPath / (baseName + extension));
		}

		for (const char* extension : SupportedExtensions)
		{
			candidates.push_back(audioDirectory / (requestedPath.string() + extension));
		}
	}

	for (const std::filesystem::path& candidate : candidates)
	{
		if (std::filesystem::is_regular_file(candidate))
		{
			return candidate.string();
		}
	}

	throw std::runtime_error(
		"Audio clip not found: " + name + " (searched assets/audio for .wav, .ogg, and .mp3)"
	);
}

void AudioClip::ChunkDeleter::operator()(Mix_Chunk* chunk) const noexcept
{
	if (chunk)
	{
		Mix_FreeChunk(chunk);
	}
}

void AudioClip::MusicDeleter::operator()(Mix_Music* music) const noexcept
{
	if (music)
	{
		Mix_FreeMusic(music);
	}
}
