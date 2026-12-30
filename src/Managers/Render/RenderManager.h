#pragma once

#include <SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <vector>
#include <algorithm>
#include <cmath>

#include "Settings/Global/GlobalLighting/GlobalLighting.h"

#include "Window/Window.h"
#include "Managers/Camera/CameraManager.h"
#include "Managers/Render/ResourceStore/ResourceTypes.h"
#include "Managers/Render/Shader/Shader.h"
#include "Managers/Render/ShadowMap/ShadowMapHelper.h"

#include "Object/Object.h"
#include "Object/Components/Base/Component.h"
#include "Object/Components/Transform/Transform.h"
#include "Object/Components/Renderer/Renderer.h"
#include "Object/Components/Light/Light.h"

struct LightData
{
	Light light;
	Transform transform;
	const Object* object;
};

/** @brief Loads rendering resources and draws scene geometry and shadow maps. */
class RenderManager
{
public:
	/** @brief Initializes rendering resources for the window and camera services. */
	RenderManager(std::weak_ptr<Window> window, std::weak_ptr<CameraManager> camera);
	/** @brief Releases rendering resources. */
	~RenderManager();

	/** @brief Advances animation playback and renders eligible scene objects. */
	void DrawObjects(const std::vector<std::shared_ptr<Object>>& objects, float deltaTime);
	/** @brief Renders eligible 2d objects. */
	void DrawObjects2D(const std::vector<std::shared_ptr<Object>>& objects);
private:
	std::weak_ptr<Window> engineWindow;
	std::weak_ptr<CameraManager> cameraManager;
	std::pair<int, int> windowSize;

	/** @brief Loads and compiles shader pairs found in the shader asset directory. */
	std::shared_ptr<ShaderStore> CompileShaders();

	/** @brief Selects the lights whose influence bounds overlap an object's bounds. */
	std::vector<const LightData*> GetLightsForObject(const std::vector<LightData>& lights, const glm::vec3& objectPosition, const glm::vec3& objectScale) const;

	std::shared_ptr<UniformStore> uniformStore;
	std::shared_ptr<ShaderStore> shaderStore;
	std::shared_ptr<ModelStore> modelStore;
	std::shared_ptr<TextureStore> textureStore;
	std::shared_ptr<ShadowMapStore> shadowMapStore;

	static const std::size_t MaxLightsPerObject{ 7 };

	static constexpr int ShadowMapSize = 2048;

	GLuint quad2DVAO{};
	GLuint quad2DVBO{};
	GLuint quad2DEBO{};

	/** @brief Creates a static quad to be re-used when drawing 2d elements. */
	void InitializeHUDQuad();

	/** @brief Builds a model matrix from an object's transform component. */
	glm::mat4 MakeModelMatrix(const Transform& transform);
	/** @brief Builds a model matrix from an object's 2D transform component. */
	glm::mat4 MakeModelMatrix(const Transform2D& transform, glm::vec2 localSize);

	/** @brief Recomputes the viewport dimensions after a window resize. */
	void CalculateViewports();

	/** @brief Uploads camera position and view-projection values to active shaders. */
	void SetCameraUniforms(glm::vec3& cameraPosition);

	/** @brief Collects active light components and their world transforms. */
	void CreateLightsVector(std::vector<LightData>& lights, const std::vector<std::shared_ptr<Object>>& objects);

	/** @brief Creates or updates shadow maps for shadow-casting lights. */
	void CreateShadowMaps(const std::vector<std::shared_ptr<Object>>& objects);

	/** @brief Renders shadow depth passes for the active lights. */
	void RenderShadowMaps(const std::vector<std::shared_ptr<Object>>& objects, const std::vector<LightData>& lights, const glm::vec3& cameraPosition);

	/** @brief Draws objects that can contribute depth to a shadow map. */
	void DrawDepthCasters(const std::vector<std::shared_ptr<Object>>& objects, Shader& depthShader);

	/** @brief Uploads an object's bone palette to the active shader. */
	void SetSkinningUniforms(Shader& shader, const Model& model, const Renderer& renderer) const;
};
