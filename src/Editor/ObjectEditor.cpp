#include "ObjectEditor.h"

void DrawObjectEditor(std::weak_ptr<SceneManager> sceneManager)
{
    auto& objects = sceneManager.lock()->GetObjects();

    static int selectedIndex = -1;

    if (ImGui::Begin("Scene"))
    {
        if (ImGui::Button("Create Object"))
        {
            auto object = std::make_shared<Object>();
            object->AddComponent<Transform>();

            objects.push_back(object);
            selectedIndex = static_cast<int>(objects.size()) - 1;
        }

        ImGui::Separator();

        for (int i = 0; i < static_cast<int>(objects.size()); ++i)
        {
            Camera* camera = objects[i]->TryGetComponent<Camera>();
            if (camera && camera->isActive) continue;

            ImGui::PushID(i);

            std::string label = "Object " + std::to_string(i);
            if (ImGui::Selectable(label.c_str(), selectedIndex == i)) selectedIndex = i;

            ImGui::PopID();
        }
    }
    ImGui::End();

    if (selectedIndex < 0 ||
        selectedIndex >= static_cast<int>(objects.size()))
    {
        return;
    }

    Object& object = *objects[selectedIndex];

    if (ImGui::Begin("Object Components"))
    {
        if (Transform* transform = object.TryGetComponent<Transform>())
        {
            ImGui::SeparatorText("Transform");
            ImGui::DragFloat3("Position", &transform->position.x, 0.1f);
            ImGui::DragFloat3("Rotation", &transform->rotation.x, 1.0f);
            ImGui::DragFloat3("Scale", &transform->scale.x, 0.01f);
        }

        if (Renderer* renderer = object.TryGetComponent<Renderer>())
        {
            ImGui::SeparatorText("Renderer");
            ImGui::Checkbox("Active##Renderer", &renderer->isActive);
            if (renderer->isActive)
            {
                ImGui::Checkbox("Use face culling##Renderer", &renderer->useFaceCulling);
                ImGui::ColorEdit3("Base color", &renderer->baseColor.x);
                ImGui::Checkbox("Affected by lights##Renderer", &renderer->affectedByLighting);
                ImGui::ColorEdit3("Specular color", &renderer->specularColor.x);
                ImGui::DragFloat("Specular strength", &renderer->specularStrength, 0.01f);
                ImGui::DragFloat("Shininess", &renderer->shininess, 1.0f);
            }

            if (ImGui::Button("Remove Renderer")) object.RemoveComponent<Renderer>();
        }

        if (Light* light = object.TryGetComponent<Light>())
        {
            ImGui::SeparatorText("Light");
            ImGui::Checkbox("Active##Light", &light->isActive);
            if (light->isActive)
            {
                const char* lightTypes[] = 
                {
                    "Point",
                    "Directional",
                    "Spot"
                };

                int selectedType = static_cast<int>(light->type);

                if (ImGui::Combo("Light type", &selectedType, lightTypes, IM_ARRAYSIZE(lightTypes)))
                {
                    light->type = static_cast<LightType>(selectedType);
                }

                ImGui::ColorEdit3("Color", &light->color.x);
                ImGui::DragFloat("Intensity", &light->intensity, 0.1f);
                ImGui::DragFloat("Range", &light->range, 0.1f);

                // Spotlights need to be clamped since they use half angles
                ImGui::DragFloat("Inner angle", &light->innerAngle, 0.1f);
                ImGui::DragFloat("Outer angle", &light->outerAngle, 0.1f);
                light->innerAngle = std::clamp(light->innerAngle, 0.0f, 89.0f);
                light->outerAngle = std::clamp(
                    light->outerAngle,
                    light->innerAngle + 0.1f,
                    89.9f
                );

                ImGui::DragFloat3("Direction offset", &light->directionOffset.x, 0.1f);

            }

            if (ImGui::Button("Remove Light")) object.RemoveComponent<Light>();
        }

        if (object.TryGetComponent<Light>() == nullptr)
        {
            if (ImGui::Button("Add Light"))
            {
                object.AddComponent<Light>();
            }
        }

        if (ImGui::Button("Remove Object"))
        {
            objects.erase(objects.begin() + selectedIndex);
            selectedIndex = -1;
        }
        

        static char modelKey[128] = "";
        static char textureKey[128] = "";
        if (object.TryGetComponent<Renderer>() == nullptr)
        {
            if (ImGui::Button("Add Renderer"))
            {
                ImGui::OpenPopup("Add Renderer");
            }
        }

        if (ImGui::BeginPopup("Add Renderer"))
        {
            ImGui::InputText("Model key", modelKey, IM_ARRAYSIZE(modelKey));
            ImGui::InputText("Texture key", textureKey, IM_ARRAYSIZE(textureKey));

            if (ImGui::Button("Add"))
            {
                object.AddComponent<Renderer>(modelKey, textureKey);

                modelKey[0] = '\0';
                textureKey[0] = '\0';
                ImGui::CloseCurrentPopup();
            }

            ImGui::SameLine();

            if (ImGui::Button("Cancel"))
                ImGui::CloseCurrentPopup();

            ImGui::EndPopup();
        }
    }
    ImGui::End();
}
