#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <algorithm>
#include <cctype>
#include <iostream>

namespace
{
/** @brief Finds a model asset with any file format supported by the loader. */
std::filesystem::path FindModelPath(const std::string& name)
{
    const std::filesystem::path modelDirectory = std::filesystem::path("assets/models") / name;
    const char* extensions[] = {
        ".obj", ".fbx", ".gltf", ".glb", ".dae", ".stl", ".ply", ".3ds"
    };

    for (const char* extension : extensions)
    {
        const auto candidate = modelDirectory / (name + extension);
        if (std::filesystem::exists(candidate))
        {
            return candidate;
        }
    }

    return {};
}
}

Model::Model(const std::string& name) : modelName(name)
{
    std::filesystem::path modelPath = FindModelPath(name);
    if (modelPath.empty())
    {
        modelPath = FindModelPath("cube");
    }

    if (modelPath.empty())
    {
        throw std::runtime_error(
            "Model asset not found: " + name + " (fallback model 'cube' was not found)"
        );
    }

    LoadModel(modelPath.string());
    SetupMesh();
}

Model::~Model()
{
    if (ebo != 0) glDeleteBuffers(1, &ebo);

    if (vbo != 0) glDeleteBuffers(1, &vbo);

    if (vao != 0) glDeleteVertexArrays(1, &vao);
}

Model::Model(Model&& other) noexcept
    : modelName(std::move(other.modelName)),
      vertices(std::move(other.vertices)),
      indices(std::move(other.indices)),
      bones(std::move(other.bones)),
      boneNamesById(std::move(other.boneNamesById)),
      clips(std::move(other.clips)),
      rootNode(std::move(other.rootNode)),
      inverseRoot(std::move(other.inverseRoot)),
      vao(std::exchange(other.vao, 0)),
      vbo(std::exchange(other.vbo, 0)),
      ebo(std::exchange(other.ebo, 0))
{
}

Model& Model::operator=(Model&& other) noexcept
{
    if (this != &other)
    {
        if (ebo != 0) glDeleteBuffers(1, &ebo);
        if (vbo != 0) glDeleteBuffers(1, &vbo);
        if (vao != 0) glDeleteVertexArrays(1, &vao);

        modelName = std::move(other.modelName);
        vertices = std::move(other.vertices);
        indices = std::move(other.indices);
        bones = std::move(other.bones);
        boneNamesById = std::move(other.boneNamesById);
        clips = std::move(other.clips);
        rootNode = std::move(other.rootNode);
        inverseRoot = std::move(other.inverseRoot);
        vao = std::exchange(other.vao, 0);
        vbo = std::exchange(other.vbo, 0);
        ebo = std::exchange(other.ebo, 0);
    }

    return *this;
}

void Model::LoadModel(const std::string& path)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
        aiProcess_JoinIdenticalVertices |
        aiProcess_GenNormals |
        aiProcess_FlipUVs
    );

    if (scene == nullptr ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) != 0 ||
        scene->mRootNode == nullptr ||
        scene->mNumMeshes == 0)
    {
        throw std::runtime_error(
            "Failed to load model: " + path + "\n" +
            importer.GetErrorString()
        );
    }

    rootNode = AnimationHelper::CopyNode(scene->mRootNode);
    inverseRoot = glm::inverse(rootNode.bindLocal);

    std::vector<glm::mat4> meshNodeTransforms(scene->mNumMeshes, glm::mat4(1.0f));
    AnimationHelper::CollectMeshTransforms(scene->mRootNode, glm::mat4(1.0f), meshNodeTransforms);
    AnimationHelper::CopyAnimationClips(scene, clips);

    for (unsigned int meshIndex = 0;
         meshIndex < scene->mNumMeshes;
         ++meshIndex)
    {
        const aiMesh* mesh = scene->mMeshes[meshIndex];
        const GLuint baseVertex = static_cast<GLuint>(vertices.size());

        for (unsigned int vertexIndex = 0;
             vertexIndex < mesh->mNumVertices;
             ++vertexIndex)
        {
            const aiVector3D& position = mesh->mVertices[vertexIndex];
            Vertex vertex;
            const glm::mat4& nodeTransform = meshNodeTransforms[meshIndex];
            const bool isSkinned = mesh->mNumBones > 0;
            const glm::vec4 sourcePosition(position.x, position.y, position.z, 1.0f);
            vertex.position = isSkinned
                ? glm::vec3(position.x, position.y, position.z)
                : glm::vec3(nodeTransform * sourcePosition);

            if (mesh->HasNormals())
            {
                const aiVector3D& normal = mesh->mNormals[vertexIndex];
                const glm::vec3 sourceNormal(normal.x, normal.y, normal.z);
                vertex.normal = isSkinned
                    ? sourceNormal
                    : glm::normalize(glm::transpose(glm::inverse(glm::mat3(nodeTransform))) * sourceNormal);
            }

            if (mesh->HasTextureCoords(0))
            {
                const aiVector3D& texCoord = mesh->mTextureCoords[0][vertexIndex];
                vertex.texCoord = glm::vec2(texCoord.x, texCoord.y);
            }

            vertices.push_back(vertex);
        }

        for (unsigned int boneIndex = 0; boneIndex < mesh->mNumBones; ++boneIndex)
        {
            const aiBone* sourceBone = mesh->mBones[boneIndex];
            const std::string boneName = sourceBone->mName.C_Str();
            auto boneIt = bones.find(boneName);

            if (boneIt == bones.end())
            {
                if (bones.size() >= 100) throw std::runtime_error("Model exceeds the 100-bone shader limit: " + path);

                BoneInfo info;
                info.id = static_cast<int>(boneNamesById.size());
                info.offset = AnimationHelper::ToGlm(sourceBone->mOffsetMatrix);
                boneNamesById.push_back(boneName);
                boneIt = bones.emplace(boneName, info).first;
            }

            const int boneId = boneIt->second.id;
            for (unsigned int weightIndex = 0; weightIndex < sourceBone->mNumWeights; ++weightIndex)
            {
                const aiVertexWeight& weight = sourceBone->mWeights[weightIndex];
                Vertex& vertex = vertices[baseVertex + weight.mVertexId];
                AnimationHelper::AddBoneInfluence(vertex, boneId, weight.mWeight);
            }
        }

        for (unsigned int faceIndex = 0; faceIndex < mesh->mNumFaces; ++faceIndex)
        {
            const aiFace& face = mesh->mFaces[faceIndex];

            for (unsigned int index = 0;
                 index < face.mNumIndices;
                 ++index)
            {
                indices.push_back(baseVertex + face.mIndices[index]);
            }
        }
    }

    for (Vertex& vertex : vertices)
    {
        const float totalWeight = vertex.boneWeights.x + vertex.boneWeights.y + vertex.boneWeights.z + vertex.boneWeights.w;
        if (totalWeight > 0.0f) vertex.boneWeights /= totalWeight;
    }

    if (vertices.empty() || indices.empty())
    {
        throw std::runtime_error(
            "Model contains no valid geometry: " + path
        );
    }

    LoadAnimationFiles(path);
}

void Model::LoadAnimationFiles(const std::filesystem::path& modelPath)
{
    const std::filesystem::path animationDirectory = modelPath.parent_path() / "animations";
    if (!std::filesystem::exists(animationDirectory)) return;
    if (bones.empty())
    {
        std::cerr << "Skipping animation files in " << animationDirectory.string()
            << ": model has no skeletal bones" << std::endl;
        return;
    }

    std::unordered_map<std::string, glm::mat4> modelRestPose;
    AnimationHelper::CollectRestPose(rootNode, modelRestPose);

    const char* supportedExtensions[] = { ".fbx", ".gltf", ".glb", ".dae" };
    for (const auto& entry : std::filesystem::directory_iterator(animationDirectory))
    {
        if (!entry.is_regular_file()) continue;

        std::string extension = entry.path().extension().string();
        std::transform(extension.begin(), extension.end(), extension.begin(),
            [](unsigned char character) { return static_cast<char>(std::tolower(character)); });

        bool supported = false;
        for (const char* candidate : supportedExtensions)
        {
            if (extension == candidate)
            {
                supported = true;
                break;
            }
        }
        if (!supported) continue;

        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(entry.path().string(), 0);
        if (!scene)
        {
            std::cerr << "Skipping animation file " << entry.path().string()
                << ": Assimp failed to read the file: " << importer.GetErrorString() << std::endl;
            continue;
        }
        if (!scene->mRootNode)
        {
            std::cerr << "Skipping animation file " << entry.path().string()
                << ": scene has no root node" << std::endl;
            continue;
        }
        if (scene->mNumAnimations == 0)
        {
            std::cerr << "Skipping animation file " << entry.path().string()
                << ": Assimp imported zero animation clips" << std::endl;
            continue;
        }

        for (unsigned int animationIndex = 0;
             animationIndex < scene->mNumAnimations;
             ++animationIndex)
        {
            const aiAnimation* sourceClip = scene->mAnimations[animationIndex];
            std::string error;
            if (!AnimationHelper::ValidateAnimationClip(sourceClip, scene->mRootNode, modelRestPose, error))
            {
                std::cerr << "Skipping animation clip in " << entry.path().string()
                    << ": " << error << std::endl;
                continue;
            }

            std::string clipName = entry.path().stem().string();
            if (scene->mNumAnimations > 1) clipName += "_" + std::to_string(animationIndex);

            if (clips.find(clipName) != clips.end())
            {
                std::cerr << "Skipping animation clip '" << clipName
                    << "': a clip with that name is already loaded" << std::endl;
                continue;
            }

            clips.emplace(clipName, AnimationHelper::CopyAnimationClip(sourceClip, clipName));
        }
    }
}

void Model::SetupMesh()
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)),
        indices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, position))
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, texCoord))
    );

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, normal))
    );

    glEnableVertexAttribArray(3);
    glVertexAttribIPointer(
        3,
        4,
        GL_INT,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, boneIds))
    );

    glEnableVertexAttribArray(4);
    glVertexAttribPointer(
        4,
        4,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, boneWeights))
    );

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

std::size_t Model::GetVertexCount() const
{
    return vertices.size();
}

std::size_t Model::GetIndexCount() const
{
    return indices.size();
}

bool Model::HasBones() const
{
    return !bones.empty();
}

std::vector<glm::mat4> Model::BuildBonePalette(
    const std::string& clipName,
    float timeSeconds,
    bool looping
) const
{
    return AnimationHelper::BuildBonePalette(
        rootNode,
        inverseRoot,
        bones,
        boneNamesById,
        clips,
        clipName,
        timeSeconds,
        looping
    );
}

void Model::Bind() const
{
    glBindVertexArray(vao);
}
