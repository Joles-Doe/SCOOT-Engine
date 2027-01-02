cmake_minimum_required(VERSION 3.24)

project(SCOOT-Engine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# --------------------------------------------------
# OpenGL
# --------------------------------------------------

find_package(OpenGL REQUIRED)

# --------------------------------------------------
# SDL2
# --------------------------------------------------

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.11
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL2)

# --------------------------------------------------
# SDL2_mixer
# --------------------------------------------------

set(BUILD_SHARED_LIBS OFF)
set(SDL2MIXER_VENDORED OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_CMD OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_FLAC OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_GME OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MOD OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MP3 ON CACHE BOOL "" FORCE)
set(SDL2MIXER_MP3_MINIMP3 ON CACHE BOOL "" FORCE)
set(SDL2MIXER_MP3_MPG123 OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MIDI OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_OPUS OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_VORBIS STB CACHE STRING "" FORCE)
set(SDL2MIXER_WAVE ON CACHE BOOL "" FORCE)
set(SDL2MIXER_WAVPACK OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG release-2.8.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL2_mixer)
unset(BUILD_SHARED_LIBS)

# --------------------------------------------------
# GLEW
# --------------------------------------------------

set(GLEW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/glew")

find_path(
    GLEW_INCLUDE_DIR
    NAMES GL/glew.h
    PATHS "${GLEW_ROOT}/include"
    NO_DEFAULT_PATH
    REQUIRED
)

find_library(
    GLEW_LIBRARY
    NAMES glew32
    PATHS "${GLEW_ROOT}/lib/Release/x64"
    NO_DEFAULT_PATH
    REQUIRED
)

add_library(GLEW::GLEW UNKNOWN IMPORTED GLOBAL)

set_target_properties(
    GLEW::GLEW
    PROPERTIES
        IMPORTED_LOCATION "${GLEW_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${GLEW_INCLUDE_DIR}"
)

# --------------------------------------------------
# GLM
# --------------------------------------------------

FetchContent_Declare(
    GLM
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(GLM)

# --------------------------------------------------
# stb
# --------------------------------------------------

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_GetProperties(stb)

if(NOT stb_POPULATED)
    FetchContent_Populate(stb)
endif()

# --------------------------------------------------
# Assimp
# --------------------------------------------------

set(BUILD_SHARED_LIBS OFF)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v6.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(assimp)

# --------------------------------------------------
# Dear ImGui
# --------------------------------------------------

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.8
    GIT_SHALLOW TRUE
)

FetchContent_GetProperties(imgui)

if(NOT imgui_POPULATED)
    FetchContent_Populate(imgui)
endif()

add_library(imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_sdl2.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp")

target_include_directories(imgui PUBLIC
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
)

target_link_libraries(imgui PUBLIC
    SDL2::SDL2
    OpenGL::GL
)

# --------------------------------------------------
# Executable
# --------------------------------------------------

add_executable(SCOOT-Engine
    src/main.cpp

 "src/Core/Core.h"
 "src/Core/Core.cpp"

 "src/Window/Window.h" 
 "src/Window/Window.cpp"

 "src/Managers/Time/TimeManager.h" 
 "src/Managers/Time/TimeManager.cpp"
 "src/Managers/Time/TimeModule.h" 
 "src/Managers/Time/TimeModule.cpp"

 "src/Managers/Event/EventManager.h"
 "src/Managers/Event/EventManager.cpp"
 "src/Managers/Event/InputModule.h"
 "src/Managers/Event/InputModule.cpp"

 "src/Managers/Camera/CameraManager.h"
 "src/Managers/Camera/CameraManager.cpp"

 "src/Managers/Render/RenderManager.h"
 "src/Managers/Render/RenderManager.cpp"

 "src/Managers/Render/ResourceStore/ResourceStore.h"
 "src/Managers/Render/ResourceStore/ResourceTypes.h"

 "src/Managers/Render/Shader/Shader.h"
 "src/Managers/Render/Shader/Shader.cpp"

 "src/Managers/Render/Model/Model.h"
 "src/Managers/Render/Model/Model.cpp"
 "src/Managers/Render/Model/AnimationHelper.h"

 "src/Managers/Render/Texture/Texture.h"
 "src/Managers/Render/Texture/Texture.cpp"

 "src/Managers/Render/ShadowMap/ShadowMap.h"
 "src/Managers/Render/ShadowMap/ShadowMap.cpp"
 "src/Managers/Render/ShadowMap/ShadowMapHelper.h"

 "src/Managers/Physics/PhysicsManager.h"
 "src/Managers/Physics/PhysicsManager.cpp"
 "src/Managers/Physics/PhysicsHelper.h"

 "src/Managers/Physics/Collision/CollisionInfo.h"

 "src/Scene/SceneManager/SceneManager.h"
 "src/Scene/SceneManager/SceneManager.cpp"

 "src/Scene/SceneIDs.h"

 "src/Scene/BaseScene/Scene.h"
 "src/Scene/BaseScene/Scene.cpp"

 "src/Editor/ObjectEditor.h"
 "src/Editor/ObjectEditor.cpp"

 "src/Object/Object.h"
 "src/Object/Object.cpp"

 "src/Object/Components/Base/Component.h"
 "src/Object/Components/Renderer/Renderer.h"
 "src/Object/Components/Transform/Transform.h"
 "src/Object/Components/Collider/Collider.h"
 "src/Object/Components/Time/Time.h"
 "src/Object/Components/Input/Input.h"
 "src/Object/Components/Light/Light.h"
 "src/Object/Components/Camera/Camera.h"
 "src/Object/Components/Rigidbody/Rigidbody.h"
 "src/Object/Components/UI/UIInteractable.h"
 "src/Object/Components/Audio/Audio.h"

 "src/Settings/Global/GlobalLighting/GlobalLighting.h"

 "src/Managers/HUD/HUDManager.h"
 "src/Managers/HUD/HUDManager.cpp"

 "src/Managers/Audio/AudioManager.h"
 "src/Managers/Audio/AudioManager.cpp"
 "src/Managers/Audio/AudioModule.h"
 "src/Managers/Audio/AudioModule.cpp"

 "src/Managers/Audio/Commands/AudioCommands.h"

 "src/Managers/Audio/AudioClip/AudioClip.h"
 "src/Managers/Audio/AudioClip/AudioClip.cpp"

 "src/Settings/Global/GlobalSound/GlobalSound.h"


 "src/Scene/CustomScenes/TestScene/TestScene.h"
 "src/Scene/CustomScenes/TestScene/TestScene.cpp"

 "src/Object/CustomObjects/FreeLookCamera/FreeLookCamera.h"
 "src/Object/CustomObjects/FreeLookCamera/FreeLookCamera.cpp"
 
 "src/Object/CustomObjects/BouncyBallTest/BouncyBallTest.h"
 "src/Object/CustomObjects/BouncyBallTest/BouncyBallTest.cpp"

 "src/Object/CustomObjects/AnimationTest/AnimationTest.h"
 "src/Object/CustomObjects/AnimationTest/AnimationTest.cpp"
)

target_compile_definitions(SCOOT-Engine PRIVATE GLM_ENABLE_EXPERIMENTAL)

target_include_directories(SCOOT-Engine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${stb_SOURCE_DIR}"
)

add_custom_command(TARGET SCOOT-Engine POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${GLEW_ROOT}/bin/Release/x64/glew32.dll"
        "$<TARGET_FILE_DIR:SCOOT-Engine>/glew32.dll"
    VERBATIM
)

# --------------------------------------------------
# Distribution
# --------------------------------------------------

install(
    TARGETS SCOOT-Engine
    RUNTIME DESTINATION .
)

install(
    FILES "${GLEW_ROOT}/bin/Release/x64/glew32.dll"
    DESTINATION .
)

# --------------------------------------------------
# Development Asset Sync
# --------------------------------------------------

add_custom_target(CopyDevAssets ALL
    COMMAND "${CMAKE_COMMAND}"
        "-DSOURCE_DIR=${CMAKE_SOURCE_DIR}/assets"
        "-DDEST_DIR=${CMAKE_BINARY_DIR}/assets"
        -P "${CMAKE_SOURCE_DIR}/SyncAssets.cmake"
    VERBATIM
)

# --------------------------------------------------
# Distribution Asset Sync
# --------------------------------------------------

add_custom_target(CopyDistAssets ALL
    COMMAND "${CMAKE_COMMAND}"
        "-DSOURCE_DIR=${CMAKE_SOURCE_DIR}/assets"
        "-DDEST_DIR=${CMAKE_SOURCE_DIR}/dist/assets"
        -P "${CMAKE_SOURCE_DIR}/SyncAssets.cmake"
    VERBATIM
)

# --------------------------------------------------
# Development GLEW DLL
# --------------------------------------------------

add_custom_target(CopyDevGLEW ALL
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${GLEW_ROOT}/bin/Release/x64/glew32.dll"
        "$<TARGET_FILE_DIR:SCOOT-Engine>/glew32.dll"
    DEPENDS SCOOT-Engine
    VERBATIM
)

# --------------------------------------------------
# Distribution GLEW DLL
# --------------------------------------------------

add_custom_target(CopyDistGLEW ALL
    COMMAND "${CMAKE_COMMAND}" -E make_directory
        "${CMAKE_SOURCE_DIR}/dist"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${GLEW_ROOT}/bin/Release/x64/glew32.dll"
        "${CMAKE_SOURCE_DIR}/dist/glew32.dll"
    VERBATIM
)

# --------------------------------------------------
# Automatic Deployment
# --------------------------------------------------

add_custom_command(TARGET SCOOT-Engine POST_BUILD
    COMMAND "${CMAKE_COMMAND}"
        --install "${CMAKE_BINARY_DIR}"
        --prefix "${CMAKE_SOURCE_DIR}/dist"
        --config "$<CONFIG>"
    VERBATIM
)

# --------------------------------------------------
# Linking
# --------------------------------------------------

target_include_directories(SCOOT-Engine PRIVATE
    "${sdl2_SOURCE_DIR}/include"
)

target_link_libraries(SCOOT-Engine PRIVATE
    SDL2::SDL2main
    SDL2::SDL2
    SDL2_mixer::SDL2_mixer-static
    GLEW::GLEW
    OpenGL::GL
    glm::glm
    imgui
    assimp
)
