#include "ObjectEditor.h"

const int sampleCounts[] = { 4, 8, 16, 32, 64 };
const char* sampleLabels[] = { "4", "8", "16", "32", "64" };

auto presetIndex = [&](int currentCount)
{
    for (int i = 0; i < IM_ARRAYSIZE(sampleCounts); ++i)
        if (sampleCounts[i] == currentCount) return i;

    return 2; // default to 16 if the current value isn't a preset
};

void DrawObjectEditor(std::weak_ptr<SceneManager> sceneManager, float avgFps)
{
    auto& objects = sceneManager.lock()->GetObjects();

    auto& globalLightSettings = GlobalLight::Get();

    if (ImGui::Begin("Performance"))
    {
        ImGui::Text("FPS: %.1f", avgFps);
    }
    ImGui::End();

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

    if (ImGui::Begin("Global Settings"))
    {
        ImGui::SeparatorText("Lighting");
        ImGui::DragFloat("Shadow Angular Radius", &globalLightSettings.shadowAngularRadius, 0.0001f, 0.001f, INFINITY);

        int filterIndex = presetIndex(globalLightSettings.filterSampleCount);
        if (ImGui::Combo("Filter samples", &filterIndex,
            sampleLabels, IM_ARRAYSIZE(sampleLabels)))
        {
            globalLightSettings.filterSampleCount = sampleCounts[filterIndex];
        }

        ImGui::Checkbox("Use PCSS Shadows##Global Settings", &globalLightSettings.useShadowPCSS);
        if (globalLightSettings.useShadowPCSS)
        {
            int blockerIndex = presetIndex(globalLightSettings.blockerSampleCount);
            if (ImGui::Combo("Blocker samples", &blockerIndex,
                sampleLabels, IM_ARRAYSIZE(sampleLabels)))
            {
                globalLightSettings.blockerSampleCount = sampleCounts[blockerIndex];
            }

            ImGui::DragFloat("PCSS Max Filter Angle", &globalLightSettings.maxFilterAnglePCSS, 0.001f, 0.0f, INFINITY);
        }
        
        //globalLightSettings.shadowAngularRadius = std::clamp(globalLightSettings.shadowAngularRadius, 0.001f, INFINITY);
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

        if (Light* light = object.TryGetComponent<Light>())
        {
            ImGui::SeparatorText("Light");
            ImGui::Checkbox("Active##Light", &light->isActive);
            if (light->isActive)
            {
                ImGui::ColorEdit3("Color", &light->color.x);
                ImGui::DragFloat("Intensity", &light->intensity, 0.1f);
                ImGui::DragFloat("Range", &light->range, 0.1f);
                ImGui::Checkbox("Casts Shadows##Light", &light->castShadows);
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
    }
    ImGui::End();
}
