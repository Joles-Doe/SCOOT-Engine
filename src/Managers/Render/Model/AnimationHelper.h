#pragma once

#include <assimp/scene.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Vertex
{
	glm::vec3 position{ 0.0f };
	glm::vec2 texCoord{ 0.0f };
	glm::vec3 normal{ 0.0f };
	glm::ivec4 boneIds{ -1 };
	glm::vec4 boneWeights{ 0.0f };
};

struct BoneInfo
{
	int id{ -1 };
	glm::mat4 offset{ 1.0f };
};

struct NodeData
{
	std::string name;
	glm::mat4 bindLocal{ 1.0f };
	std::vector<NodeData> children;
};

struct PositionKey 
{ 
	float time{ 0.0f }; 
	glm::vec3 value{ 0.0f }; 
};

struct RotationKey 
{ 
	float time{ 0.0f }; 
	glm::quat value{ 1.0f, 0.0f, 0.0f, 0.0f }; 
};

struct ScaleKey 
{ 
	float time{ 0.0f }; 
	glm::vec3 value{ 1.0f }; 
};

struct NodeChannel
{
	std::string nodeName;
	std::vector<PositionKey> positions;
	std::vector<RotationKey> rotations;
	std::vector<ScaleKey> scales;
};

struct AnimationClip
{
	std::string name;
	float durationTicks{ 0.0f };
	float ticksPerSecond{ 25.0f };
	std::unordered_map<std::string, NodeChannel> channels;
};

/** @brief Holds helpers for importing and evaluating skeletal animation data. */
namespace AnimationHelper
{
constexpr std::size_t MaxBoneInfluences = 4;

/** @brief Converts an Assimp matrix to GLM's matrix. */
inline glm::mat4 ToGlm(const aiMatrix4x4& matrix)
{
	return glm::transpose(glm::make_mat4(&matrix.a1));
}

/** @brief Copies an Assimp node hierarchy into model-owned data. */
inline NodeData CopyNode(const aiNode* source)
{
	NodeData result;
	result.name = source->mName.C_Str();
	result.bindLocal = ToGlm(source->mTransformation);

	for (unsigned int i = 0; i < source->mNumChildren; ++i)
		result.children.push_back(CopyNode(source->mChildren[i]));

	return result;
}

/** @brief Collects each scene mesh's accumulated node transforms. */
inline void CollectMeshTransforms(const aiNode* node, const glm::mat4& parentTransform, std::vector<glm::mat4>& meshTransforms)
{
	const glm::mat4 globalTransform = parentTransform * ToGlm(node->mTransformation);
	for (unsigned int i = 0; i < node->mNumMeshes; ++i)
	{
		const unsigned int meshIndex = node->mMeshes[i];
		if (meshIndex < meshTransforms.size()) meshTransforms[meshIndex] = globalTransform;
	}

	for (unsigned int i = 0; i < node->mNumChildren; ++i)
	{
		CollectMeshTransforms(node->mChildren[i], globalTransform, meshTransforms);
	}
}

/** @brief Copies one Assimp animation clip into engine-owned structures. */
inline AnimationClip CopyAnimationClip(const aiAnimation* source, const std::string& clipName = {})
{
	AnimationClip clip;

	clip.name = !clipName.empty()
		? clipName
		: (source->mName.length > 0 ? source->mName.C_Str() : "clip");

	clip.durationTicks = static_cast<float>(source->mDuration);

	clip.ticksPerSecond = source->mTicksPerSecond > 0.0
		? static_cast<float>(source->mTicksPerSecond)
		: 25.0f;

	for (unsigned int channelIndex = 0; channelIndex < source->mNumChannels; ++channelIndex)
	{
		const aiNodeAnim* sourceChannel = source->mChannels[channelIndex];
		NodeChannel channel;
		channel.nodeName = sourceChannel->mNodeName.C_Str();

		for (unsigned int keyIndex = 0; keyIndex < sourceChannel->mNumPositionKeys; ++keyIndex)
		{
			const aiVectorKey& key = sourceChannel->mPositionKeys[keyIndex];
			channel.positions.push_back({
				static_cast<float>(key.mTime),
				{ key.mValue.x, key.mValue.y, key.mValue.z }
			});
		}

		for (unsigned int keyIndex = 0; keyIndex < sourceChannel->mNumRotationKeys; ++keyIndex)
		{
			const aiQuatKey& key = sourceChannel->mRotationKeys[keyIndex];
			channel.rotations.push_back({
				static_cast<float>(key.mTime),
				{ key.mValue.w, key.mValue.x, key.mValue.y, key.mValue.z }
			});
		}

		for (unsigned int keyIndex = 0; keyIndex < sourceChannel->mNumScalingKeys; ++keyIndex)
		{
			const aiVectorKey& key = sourceChannel->mScalingKeys[keyIndex];
			channel.scales.push_back({
				static_cast<float>(key.mTime),
				{ key.mValue.x, key.mValue.y, key.mValue.z }
			});
		}

		clip.channels.insert_or_assign(channel.nodeName, std::move(channel));
	}

	return clip;
}

/** @brief Copies all clips in a scene, naming them from Assimp or by fallback index. */
inline void CopyAnimationClips(const aiScene* scene, std::unordered_map<std::string, AnimationClip>& clips)
{
	for (unsigned int animationIndex = 0; animationIndex < scene->mNumAnimations; ++animationIndex)
	{
		const aiAnimation* source = scene->mAnimations[animationIndex];
		std::string clipName = source->mName.length > 0
			? source->mName.C_Str()
			: "clip_" + std::to_string(animationIndex);
		clips.insert_or_assign(clipName, CopyAnimationClip(source, clipName));
	}
}

/** @brief Copies node-local rest transforms by node name for compatibility checks. */
inline void CollectRestPose(const NodeData& node, std::unordered_map<std::string, glm::mat4>& restPose)
{
	restPose.insert_or_assign(node.name, node.bindLocal);
	for (const NodeData& child : node.children) CollectRestPose(child, restPose);
}

/** @brief Checks that animation key times are finite, ordered, and within clip duration. */
template <typename Key>
inline bool ValidKeyTimes(const Key* keys, unsigned int count, float duration)
{
	for (unsigned int i = 0; i < count; ++i)
	{
		const float time = static_cast<float>(keys[i].mTime);
		if (!std::isfinite(time) || time < 0.0f || time > duration + 0.001f)
			return false;
		if (i > 0 && time < static_cast<float>(keys[i - 1].mTime))
			return false;
	}
	return true;
}

/** @brief Checks one sidecar clip's channels and rest transforms against the model rig. */
inline bool ValidateAnimationClip(
	const aiAnimation* clip,
	const aiNode* clipRoot,
	const std::unordered_map<std::string, glm::mat4>& modelRestPose,
	std::string& error
)
{
	if (!clip || !clipRoot)
	{
		error = "missing animation or root node";
		return false;
	}
	if (!std::isfinite(clip->mDuration) || clip->mDuration <= 0.0 || clip->mNumChannels == 0)
	{
		error = "clip has no duration or channels";
		return false;
	}

	const NodeData clipNodeTree = CopyNode(clipRoot);
	std::unordered_map<std::string, glm::mat4> clipRestPose;
	CollectRestPose(clipNodeTree, clipRestPose);
	for (unsigned int i = 0; i < clip->mNumChannels; ++i)
	{
		const aiNodeAnim* channel = clip->mChannels[i];
		const std::string nodeName = channel->mNodeName.C_Str();
		if (channel->mNumPositionKeys == 0 &&
			channel->mNumRotationKeys == 0 &&
			channel->mNumScalingKeys == 0)
		{
			error = "channel has no keys for node '" + nodeName + "'";
			return false;
		}

		const auto modelNode = modelRestPose.find(nodeName);
		const auto clipNode = clipRestPose.find(nodeName);
		if (modelNode == modelRestPose.end() || clipNode == clipRestPose.end())
		{
			error = "channel node '" + nodeName + "' is missing from a rig";
			return false;
		}

		for (int row = 0; row < 4; ++row)
		{
			for (int column = 0; column < 4; ++column)
			{
				if (std::abs(modelNode->second[column][row] - clipNode->second[column][row]) > 0.001f)
				{
					error = "rest transform differs for node '" + nodeName + "'";
					return false;
				}
			}
		}

		const float duration = static_cast<float>(clip->mDuration);
		if (!ValidKeyTimes(channel->mPositionKeys, channel->mNumPositionKeys, duration) ||
			!ValidKeyTimes(channel->mRotationKeys, channel->mNumRotationKeys, duration) ||
			!ValidKeyTimes(channel->mScalingKeys, channel->mNumScalingKeys, duration))
		{
			error = "channel has invalid key times for node '" + nodeName + "'";
			return false;
		}
	}

	return true;
}

/** @brief Adds a vertex bone influence while retaining the four strongest weights. */
inline void AddBoneInfluence(Vertex& vertex, int boneId, float weight)
{
	for (std::size_t i = 0; i < MaxBoneInfluences; ++i)
	{
		if (vertex.boneIds[static_cast<glm::length_t>(i)] == -1)
		{
			vertex.boneIds[static_cast<glm::length_t>(i)] = boneId;
			vertex.boneWeights[static_cast<glm::length_t>(i)] = weight;
			return;
		}
	}

	std::size_t smallest = 0;
	for (std::size_t i = 1; i < MaxBoneInfluences; ++i)
	{
		if (vertex.boneWeights[static_cast<glm::length_t>(i)] <
			vertex.boneWeights[static_cast<glm::length_t>(smallest)])
		{
			smallest = i;
		}
	}

	if (weight > vertex.boneWeights[static_cast<glm::length_t>(smallest)])
	{
		vertex.boneIds[static_cast<glm::length_t>(smallest)] = boneId;
		vertex.boneWeights[static_cast<glm::length_t>(smallest)] = weight;
	}
}

/** @brief Samples a sorted animation key array at the requested clip time. */
template <typename Key, typename Value, typename Interpolator>
Value SampleKeys(const std::vector<Key>& keys, float time, const Value& fallback, Interpolator interpolate)
{
	if (keys.empty()) return fallback;
	if (keys.size() == 1 || time <= keys.front().time) return keys.front().value;
	if (time >= keys.back().time) return keys.back().value;

	for (std::size_t i = 0; i + 1 < keys.size(); ++i)
	{
		if (time > keys[i + 1].time) continue;

		const float span = keys[i + 1].time - keys[i].time;
		const float amount = span > 0.0f ? (time - keys[i].time) / span : 0.0f;
		return interpolate(keys[i].value, keys[i + 1].value, amount);
	}

	return keys.back().value;
}

/** @brief Evaluates one node and it's children into the current bone palette. */
inline void EvaluateNode(
	const NodeData& node,
	const glm::mat4& parentTransform,
	const AnimationClip* clip,
	float timeTicks,
	const glm::mat4& inverseRoot,
	const std::unordered_map<std::string, BoneInfo>& bones,
	std::vector<glm::mat4>& palette
)
{
	glm::vec3 scale(1.0f);
	glm::quat rotation(1.0f, 0.0f, 0.0f, 0.0f);
	glm::vec3 position(0.0f);
	glm::vec3 skew(0.0f);
	glm::vec4 perspective(0.0f);
	glm::decompose(node.bindLocal, scale, rotation, position, skew, perspective);

	glm::mat4 localTransform = node.bindLocal;
	if (clip)
	{
		const auto channelIt = clip->channels.find(node.name);
		if (channelIt != clip->channels.end())
		{
			const NodeChannel& channel = channelIt->second;
			position = SampleKeys(
				channel.positions, timeTicks, position,
				[](const glm::vec3& a, const glm::vec3& b, float t) { return glm::mix(a, b, t); }
			);
			scale = SampleKeys(
				channel.scales, timeTicks, scale,
				[](const glm::vec3& a, const glm::vec3& b, float t) { return glm::mix(a, b, t); }
			);
			rotation = SampleKeys(
				channel.rotations, timeTicks, rotation,
				[](const glm::quat& a, const glm::quat& b, float t) { return glm::normalize(glm::slerp(a, b, t)); }
			);

			localTransform =
				glm::translate(glm::mat4(1.0f), position) *
				glm::mat4_cast(rotation) *
				glm::scale(glm::mat4(1.0f), scale);
		}
	}

	const glm::mat4 globalTransform = parentTransform * localTransform;
	const auto boneIt = bones.find(node.name);
	if (boneIt != bones.end() && boneIt->second.id >= 0 && static_cast<std::size_t>(boneIt->second.id) < palette.size())
	{
		palette[boneIt->second.id] = inverseRoot * globalTransform * boneIt->second.offset;
	}

	// evaluate children
	for (const NodeData& child : node.children)
	{
		EvaluateNode(child, globalTransform, clip, timeTicks, inverseRoot, bones, palette);
	}
}

/** @brief Builds the model-space bone transforms for a clip time. */
inline std::vector<glm::mat4> BuildBonePalette(
	const NodeData& rootNode,
	const glm::mat4& inverseRoot,
	const std::unordered_map<std::string, BoneInfo>& bones,
	const std::vector<std::string>& boneNamesById,
	const std::unordered_map<std::string, AnimationClip>& clips,
	const std::string& clipName,
	float timeSeconds,
	bool looping
)
{
	std::vector<glm::mat4> palette(boneNamesById.size(), glm::mat4(1.0f));
	if (palette.empty()) return palette;

	const AnimationClip* clip = nullptr;
	const auto clipIt = clips.find(clipName);
	if (clipIt != clips.end()) clip = &clipIt->second;

	float timeTicks = 0.0f;
	if (clip && clip->durationTicks > 0.0f)
	{
		timeTicks = std::max(timeSeconds, 0.0f) * clip->ticksPerSecond;
		if (looping) timeTicks = std::fmod(timeTicks, clip->durationTicks);
		else timeTicks = std::min(timeTicks, clip->durationTicks);
	}

	EvaluateNode(rootNode, glm::mat4(1.0f), clip, timeTicks, inverseRoot, bones, palette);
	return palette;
}
}
