#define STB_IMAGE_IMPLEMENTATION

#include <SDL.h>
#include <memory>

#include "Core/Core.h"

int main(int argc, char* argv[])
{
    srand(time(NULL));
    
    auto core = std::make_unique<Core>();

    do
    {
        core->Update();
    } while (!core->QuitProgram());

    return 0;
}

/// Currently, I'm building this as a console app (for testing purposes).
/// When submitting, change "add_executable(SCOOT-Engine" to "add_executable(SCOOT-Engine WIN32"
/// 
/// 
/// 
/// 
/// 
/// Currently needing implementing:
/// - Directional and Spot lights
/// - - Done, but Directional lights should be included regardless of distance
/// 
/// - Shadow Casting and Shadow map passing
/// 
/// - Potentially raycasting? real time lighting? Reflections?
/// 
/// - PBR Techniques