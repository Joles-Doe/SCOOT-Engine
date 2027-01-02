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


/*

- Scene communicator (to tell current scene to create an object and add it to the list)

- Additional efficiency enhancements
- - Frustum Culling / Culling what the camera can't see
- - Chunk streaming? (Likely won't be implemented)

- - - I'm going to stay away from multithreading for the time being, unless I have A LOT of time left remaining on the assignment
*/