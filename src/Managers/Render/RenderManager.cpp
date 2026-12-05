#include "RenderManager.h"

RenderManager::RenderManager(std::weak_ptr<Window> window, std::weak_ptr<CameraManager> camera)
{
	engineWindow = window;
	cameraManager = camera;

	shaderStore = CompileShaders();

	modelStore = std::make_shared<ModelStore>();

	textureStore = std::make_shared<TextureStore>();

	uniformStore = std::make_shared<UniformStore>();
	uniformStore->Set("uPerspectiveProjection", {});
	uniformStore->Set("uOrthographicProjection", {});
	uniformStore->Set("uTexture", 0);

	if (std::shared_ptr<Window> sharedWin = engineWindow.lock())
	{
		windowSize = sharedWin->GetSize();

		glViewport(0, 0, windowSize.first, windowSize.second);
		const float aspectRatio = static_cast<float>(windowSize.first) / static_cast<float>(windowSize.second);
		glm::mat4 perspectiveProj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
		glm::mat4 orthographicProj = glm::ortho(0.0f, (float)windowSize.first, (float)windowSize.second, 0.0f);

		uniformStore->Set("uPerspectiveProjection", perspectiveProj);
		uniformStore->Set("uOrthographicProjection", orthographicProj);
	}

	shadowMapStore = std::make_shared<ShadowMapStore>();

	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);

}

RenderManager::~RenderManager()
{

}

void RenderManager::DrawObjects(const std::vector<std::shared_ptr<Object>>& objects)
{
	// Clear Buffers
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Calculate Viewports in case of resize
	CalculateViewports();

	// Camera related transforms
	glm::vec3 cameraPos;
	SetCameraUniforms(cameraPos);

	// Create the lights vector
	std::vector<LightData> lights;
	lights.reserve(objects.size());
	CreateLightsVector(lights, objects);

	// Create new shadow maps
	CreateShadowMaps(objects);
	
	// Render shadow maps
	RenderShadowMaps(objects, lights, cameraPos);

	// Model pass - draw each model with an active renderer component
	for (const auto& obj : objects)
	{
		if (!obj) continue;
		auto* renderer = obj->TryGetComponent<Renderer>();
		auto* transform = obj->TryGetComponent<Transform>();
		if (!renderer || !renderer->isActive || !transform) continue;
		{
			Renderer objectRenderComponent = *renderer;

			auto model = modelStore->Get<Model>(objectRenderComponent.modelName);
			if (!model)
			{
				modelStore->Set(objectRenderComponent.modelName, Model(objectRenderComponent.modelName));
				model = modelStore->Get<Model>(objectRenderComponent.modelName);
			}
			model->Bind();

			auto texture = textureStore->Get<Texture>(objectRenderComponent.textureName);
			if (!texture)
			{
				textureStore->Set(objectRenderComponent.textureName, Texture(objectRenderComponent.textureName));
				texture = textureStore->Get<Texture>(objectRenderComponent.textureName);
			}
			glActiveTexture(GL_TEXTURE0);
			texture->Bind();
			
			// Set generic uniforms (position, scale, rotation, texture etc)
			uniformStore->Set("uModel", MakeModelMatrix(*transform));

			Shader* shader;
			if (renderer->affectedByLighting) shader = shaderStore->Get<Shader>("defaultLight");
			else shader = shaderStore->Get<Shader>("default");

			// Activate shader 
			glUseProgram(shader->ID());
			
			if (renderer->affectedByLighting)
			{
				// Get lights that affect object
				const std::vector<const LightData*> affectingLights = GetLightsForObject(lights, transform->position);

				constexpr int FirstShadowTextureUnit = 1; // unit 0 is uTexture

				// Upload light specific information directly to shader - keeping this in uniform store is memory heavy
				const int lightCount = static_cast<int>(affectingLights.size());
				shader->SetUniform("uLightCount", lightCount);
				for (int i = 0; i < lightCount; ++i)
				{
					const LightData& data = *affectingLights[i];
					const std::string prefix = "uLights[" + std::to_string(i) + "].";

					int type = 0;
					switch (data.light.type)
					{
						case LightType::Point:
							type = 0; 
							break;
						case LightType::Directional:
							type = 1;
							break;
						case LightType::Spot:
							type = 2; 
							break;
					}

					const float innerCos = std::cos(glm::radians(data.light.innerAngle));
					const float outerCos = std::cos(glm::radians(data.light.outerAngle));

					shader->SetUniform(prefix + "type", type);
					shader->SetUniform(prefix + "position", data.transform.position);
					shader->SetUniform(prefix + "direction", data.direction);
					shader->SetUniform(prefix + "color", data.light.color);
					shader->SetUniform(prefix + "intensity", data.light.intensity);
					shader->SetUniform(prefix + "range", data.light.range);
					shader->SetUniform(prefix + "innerCos", innerCos);
					shader->SetUniform(prefix + "outerCos", outerCos);

					// Upload shadow map information
					const std::string key = ShadowMapKey(data.object);
					ShadowMap* map = data.light.castShadows ? shadowMapStore->Get<ShadowMap>(key) : nullptr;

					const bool hasShadowMap = (map != nullptr);
					shader->SetUniform(prefix + "hasShadowMap", hasShadowMap ? 1 : 0);

					if (!hasShadowMap) continue;

					const int textureUnit = FirstShadowTextureUnit + i;
					glActiveTexture(GL_TEXTURE0 + textureUnit);

					const std::string index = "[" + std::to_string(i) + "]";
					shader->SetUniform("uLightHasShadow" + index, hasShadowMap ? 1 : 0);

					if (map->Type() == ShadowMapType::PointCube)
					{
						glActiveTexture(GL_TEXTURE0 + textureUnit);
						glBindTexture(GL_TEXTURE_CUBE_MAP, map->Texture());

						shader->SetUniform("uShadowCubes" + index, textureUnit);
						shader->SetUniform("uShadowFarPlane" + index, data.light.range);
					}
					else
					{
						glActiveTexture(GL_TEXTURE0 + textureUnit);
						glBindTexture(GL_TEXTURE_2D, map->Texture());

						shader->SetUniform("uShadowMaps2D" + index, textureUnit);
						shader->SetUniform(
							"uShadowType" + index,
							static_cast<int>(map->Type())
						);

						const glm::mat4 lightSpaceMatrix =
							map->Type() == ShadowMapType::Directional2D
							? MakeDirectionalLightMatrix(cameraPos, data)
							: MakeSpotLightMatrix(data);

						shader->SetUniform("uLightSpaceMatrices" + index, lightSpaceMatrix);
					}
					shader->SetUniform("uShadowType" + index, static_cast<int>(map->Type()));
				}
			}

			// Upload renderer specific information to uniform store
			uniformStore->Set("uBaseColor", objectRenderComponent.baseColor);
			uniformStore->Set("uSpecularColor", objectRenderComponent.specularColor);
			uniformStore->Set("uSpecularStrength", objectRenderComponent.specularStrength);
			uniformStore->Set("uShininess", objectRenderComponent.shininess);

			// for each uniform (x) in default shader
			for (std::string x : shader->GetUniformList())
			{
				auto* value = uniformStore->Get(x);
				if (!value) continue;

				std::visit([&](const auto& uniform)
				{
					using T = std::decay_t<decltype(uniform)>;
					if constexpr (!std::is_same_v<T, std::monostate>)
					{
						shader->SetUniform(x, uniform);
					}
				}, *value);
			}

			if (!renderer->useFaceCulling)
			{
				glDisable(GL_CULL_FACE);
			}

			// Draw shape
			glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(model->GetIndexCount()), GL_UNSIGNED_INT, nullptr);

			// Reset the state
			glBindVertexArray(0);
			glBindTexture(GL_TEXTURE_2D, 0);

			if (!renderer->useFaceCulling)
			{
				glEnable(GL_CULL_FACE);
			}

			glUseProgram(0);
		}
	}
}



std::shared_ptr<ShaderStore> RenderManager::CompileShaders()
{
	namespace fs = std::filesystem;

	std::shared_ptr<ShaderStore> store = std::make_shared<ShaderStore>();

	for (const auto& entry : fs::recursive_directory_iterator("assets/shaders"))
	{
		if (!entry.is_regular_file()) continue;

		const fs::path& path = entry.path();

		// Only discover vertex shaders
		if (path.extension() != ".vert") continue;

		std::string shaderName = path.stem().string();

		// Check for matching fragment shader in the same directory
		fs::path fragmentPath = path.parent_path() / (shaderName + ".frag");

		if (!fs::exists(fragmentPath))
		{
			std::cout << "Missing fragment shader for: " << shaderName << " - will not compile" << std::endl;
			continue;
		}

		// At this point, shader exists - create shader object and append it to shader store
		store->Set(shaderName, Shader(path.string(), fragmentPath.string()));
	}

	return store;
}

std::vector<const LightData*> RenderManager::GetLightsForObject(const std::vector<LightData>& lights, const glm::vec3& objectPosition) const
{
	std::vector<std::pair<float, const LightData*>> rankedLights;
	rankedLights.reserve(lights.size());

	for (const LightData& lightData : lights)
	{
		float score = lightData.light.intensity;

		if (lightData.light.type != LightType::Directional)
		{
			const glm::vec3 offset = lightData.transform.position - objectPosition;
			const float distanceSquared = glm::dot(offset, offset);
			const float rangeSquared = lightData.light.range * lightData.light.range;

			if (distanceSquared > rangeSquared) continue;

			const float distance = std::sqrt(distanceSquared);
			score /= 1.0f + distance;
		}

		rankedLights.emplace_back(score, &lightData);
	}

	const std::size_t selectedCount = std::min(MaxLightsPerObject, rankedLights.size());

	std::partial_sort(
		rankedLights.begin(),
		rankedLights.begin() + selectedCount,
		rankedLights.end(),
		[](const auto& a, const auto& b)
		{
			return a.first > b.first;
		});

	std::vector<const LightData*> selectedLights;
	selectedLights.reserve(selectedCount);

	for (std::size_t i = 0; i < selectedCount; ++i)
	{
		selectedLights.push_back(rankedLights[i].second);
	}

	return selectedLights;
}

glm::mat4 RenderManager::MakeDirectionalLightMatrix(const glm::vec3& cameraPos, const LightData& light) const
{
	float radius = 30.0f; // world units around the camera

	glm::mat4 lightView = glm::lookAt(
		cameraPos - light.direction * 50.0f, // place the light camera against the rays
		cameraPos,
		glm::vec3(0, 1, 0)
	);

	glm::mat4 lightProjection = glm::ortho(
		-radius, radius,
		-radius, radius,
		0.1f, 100.0f
	);

	return lightProjection * lightView;
}

glm::mat4 RenderManager::MakeSpotLightMatrix(const LightData& light) const
{
	const float nearPlane = 0.1f;
	const float farPlane = light.light.range;
	const float fov = glm::radians(light.light.outerAngle * 2.0f);

	const glm::mat4 projection = glm::perspective(fov, 1.0f, nearPlane, farPlane);

	const glm::mat4 view = glm::lookAt(
		light.transform.position,
		light.transform.position + light.direction,
		glm::vec3(0, 1, 0)
	);

	return projection * view;
}

glm::mat4 RenderManager::MakeModelMatrix(const Transform& transform)
{
	glm::mat4 model{ 1.0f };
	model = glm::translate(model, transform.position);
	model = glm::rotate(model, glm::radians(transform.rotation.x), { 1, 0, 0 });
	model = glm::rotate(model, glm::radians(transform.rotation.y), { 0, 1, 0 });
	model = glm::rotate(model, glm::radians(transform.rotation.z), { 0, 0, 1 });
	model = glm::scale(model, transform.scale);
	return model;
}

void RenderManager::CalculateViewports()
{
	if (std::shared_ptr<Window> sharedWin = engineWindow.lock())
	{
		std::pair<int, int> currentSize = sharedWin->GetSize();

		if (windowSize != currentSize)
		{
			windowSize = currentSize;

			glViewport(0, 0, windowSize.first, windowSize.second);
			const float aspectRatio = static_cast<float>(windowSize.first) / static_cast<float>(windowSize.second);
			glm::mat4 perspectiveProj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
			glm::mat4 orthographicProj = glm::ortho(0.0f, (float)windowSize.first, (float)windowSize.second, 0.0f);

			uniformStore->Set("uPerspectiveProjection", perspectiveProj);
			uniformStore->Set("uOrthographicProjection", orthographicProj);
		}
	}
}

void RenderManager::SetCameraUniforms(glm::vec3& cameraPosition)
{
	glm::mat4 view{ 1.0f };
	if (std::shared_ptr<Object> cameraObject = cameraManager.lock()->ActiveCamera().lock())
	{
		const Camera* camera = cameraObject->TryGetComponent<Camera>();
		const Transform* transform = cameraObject->TryGetComponent<Transform>();
		if (camera && transform)
		{
			cameraPosition = transform->position;

			glm::mat4 cameraWorld = glm::translate(glm::mat4(1.0f), transform->position);

			cameraWorld = glm::rotate(cameraWorld, glm::radians(transform->rotation.y), { 0, 1, 0 });
			cameraWorld = glm::rotate(cameraWorld, glm::radians(transform->rotation.x), { 1, 0, 0 });
			cameraWorld = glm::rotate(cameraWorld, glm::radians(transform->rotation.z), { 0, 0, 1 });

			view = glm::inverse(cameraWorld);
		}
	}
	uniformStore->Set("uCameraPosition", cameraPosition);
	uniformStore->Set("uView", view);
}

void RenderManager::CreateLightsVector(std::vector<LightData>& lights, const std::vector<std::shared_ptr<Object>>& objects)
{
	for (const auto& obj : objects)
	{
		if (!obj) continue;

		auto* light = obj->TryGetComponent<Light>();
		auto* transform = obj->TryGetComponent<Transform>();
		if (!light || !light->isActive || !transform) continue;

		glm::mat4 rotation(1.0f);
		rotation = glm::rotate(rotation, glm::radians(transform->rotation.y + light->directionOffset.y), { 0, 1, 0 });
		rotation = glm::rotate(rotation, glm::radians(transform->rotation.x + light->directionOffset.x), { 1, 0, 0 });
		rotation = glm::rotate(rotation, glm::radians(transform->rotation.z + light->directionOffset.z), { 0, 0, 1 });

		const glm::vec3 localForward{ 0, 0, -1 };
		const glm::vec3 direction = glm::normalize(glm::vec3(rotation * glm::vec4(localForward, 0.0f)));

		lights.push_back({ *light, *transform, direction, obj.get() });
	}
}

void RenderManager::CreateShadowMaps(const std::vector<std::shared_ptr<Object>>& objects)
{
	for (const auto& obj : objects)
	{
		if (!obj) continue;

		const Light* light = obj->TryGetComponent<Light>();
		if (!light || !light->isActive || !light->castShadows) continue;

		const std::string key = ShadowMapKey(obj.get());
		if (!shadowMapStore->Get<ShadowMap>(key))
		{
			const ShadowMapType mapType = ToShadowMapType(light->type);
			shadowMapStore->Set(key, ShadowMap(mapType, ShadowMapSize));
		}
		// If light type has changed
		else if (shadowMapStore->Get<ShadowMap>(key)->Type() != ToShadowMapType(light->type))
		{
			const ShadowMapType mapType = ToShadowMapType(light->type);
			shadowMapStore->Replace(key, ShadowMap(mapType, ShadowMapSize));
		}
	}
}

void RenderManager::RenderShadowMaps(const std::vector<std::shared_ptr<Object>>& objects, const std::vector<LightData>& lights, const glm::vec3& cameraPosition)
{
	Shader* depthShader = shaderStore->Get<Shader>("depth");

	for (const LightData& light : lights)
	{
		if (!light.light.castShadows) continue;

		const std::string key = ShadowMapKey(light.object);
		ShadowMap* map = shadowMapStore->Get<ShadowMap>(key);
		if (!map) continue;

		glViewport(0, 0, ShadowMapSize, ShadowMapSize);
		glBindFramebuffer(GL_FRAMEBUFFER, map->Framebuffer());
		glUseProgram(depthShader->ID());

		if (map->Type() == ShadowMapType::PointCube)
		{
			// A point light sees the scene in six directions.
			constexpr float nearPlane = 0.1f;
			const float farPlane = light.light.range;

			const glm::mat4 projection = glm::perspective(glm::radians(90.0f), 1.0f, nearPlane, farPlane);

			const glm::vec3 directions[] = {
				{ 1, 0, 0 }, { -1, 0, 0 },
				{ 0, 1, 0 }, { 0, -1, 0 },
				{ 0, 0, 1 }, { 0, 0, -1 }
			};
			const glm::vec3 upVectors[] = {
				{ 0, -1, 0 }, { 0, -1, 0 },
				{ 0, 0, 1 }, { 0, 0, -1 },
				{ 0, -1, 0 }, { 0, -1, 0 }
			};

			for (int face = 0; face < 6; ++face)
			{
				map->AttachCubeFace(face);
				glClear(GL_DEPTH_BUFFER_BIT);

				const glm::mat4 view = glm::lookAt(
					light.transform.position,
					light.transform.position + directions[face],
					upVectors[face]
				);

				depthShader->SetUniform("uLightSpaceMatrix", projection * view);
				depthShader->SetUniform("uLightPosition", light.transform.position);
				depthShader->SetUniform("uFarPlane", farPlane);
				depthShader->SetUniform("uPointDepth", 1);

				// Draw every active Renderer using its model matrix.
				// See the shared caster loop below.
				DrawDepthCasters(objects, *depthShader);
			}
		}
		else
		{
			glm::mat4 projection;
			glm::mat4 view;

			if (map->Type() == ShadowMapType::Directional2D)
			{
				// Orthographic coverage around the active camera.
				constexpr float radius = 30.0f;
				const glm::vec3 target = cameraPosition;

				projection = glm::ortho(
					-radius, radius, -radius, radius, 0.1f, 100.0f
				);
				view = glm::lookAt(
					target - light.direction * 50.0f,
					target,
					glm::vec3(0, 1, 0)
				);
			}
			else // Spot2D
			{
				const float fov = glm::radians(light.light.outerAngle * 2.0f);

				projection = glm::perspective(
					fov, 1.0f, 0.1f, light.light.range
				);
				view = glm::lookAt(
					light.transform.position,
					light.transform.position + light.direction,
					glm::vec3(0, 1, 0)
				);
			}

			glClear(GL_DEPTH_BUFFER_BIT);
			depthShader->SetUniform("uLightSpaceMatrix", projection * view);
			depthShader->SetUniform("uPointDepth", 0);

			DrawDepthCasters(objects, *depthShader);
		}
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, windowSize.first, windowSize.second);
	glUseProgram(0);
}

void RenderManager::DrawDepthCasters(const std::vector<std::shared_ptr<Object>>& objects, Shader& depthShader)
{
	for (const auto& obj : objects)
	{
		if (!obj) continue;

		const auto* renderer = obj->TryGetComponent<Renderer>();
		const auto* transform = obj->TryGetComponent<Transform>();
		if (!renderer || !renderer->isActive || !transform) continue;

		Model* model = modelStore->Get<Model>(renderer->modelName);
		if (!model)
		{
			modelStore->Set(renderer->modelName, Model(renderer->modelName));
			model = modelStore->Get<Model>(renderer->modelName);
		}

		model->Bind();
		depthShader.SetUniform("uModel", MakeModelMatrix(*transform));

		glDrawElements(
			GL_TRIANGLES,
			static_cast<GLsizei>(model->GetIndexCount()),
			GL_UNSIGNED_INT,
			nullptr
		);

		glBindVertexArray(0);
	}
}
