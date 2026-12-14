#pragma once

#include <imgui.h>
#include <memory>
#include <string>
#include <algorithm>

#include "Settings/Global/GlobalLighting/GlobalLighting.h"

#include "Scene/SceneManager/SceneManager.h"
#include "Managers/Time/TimeModule.h"
#include "Object/Object.h"
#include "Object/Components/Transform/Transform.h"
#include "Object/Components/Renderer/Renderer.h"
#include "Object/Components/Light/Light.h"
#include "Object/Components/Camera/Camera.h"

class SceneManager;

/** @brief ImGUI editor for GCP scene control. */
void DrawObjectEditor(std::weak_ptr<SceneManager> sceneManager, float avgFps);
