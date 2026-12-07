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
/// 
/// - Shadow Casting and Shadow map passing
/// - - Shadow Mapping is done - casting for point lights complete (still need to do directional and spotlights)
/// 
/// - Soft Shadows
/// - Additional Shadow techniques