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
Currently exists:

- Input

- Time

- Scenes

- Cameras (Kind of? You set the main camera in the scene and it keeps track of it)

- Rendering (Basic point lighting - Can make some tweaks to the ambient lighting in the shader if there's an issue with general light levels)


Needs adding

XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
- Physics (Currently have a collider component with minimal information)
- - Rigidbody component
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX

- Model Animation (Existing model importing needs some tweaking. Will need to experiment)
- - https://chatgpt.com/s/cx_6b21f8aa940c8191944097c8bdbfb82c

- HUD

- Audio

- Additional efficiency enhancements
- - Frustum Culling / Culling what the camera can't see
- - Spatial partitioning
- - Chunk streaming? (Likely won't be implemented)

- - - I'm going to stay away from multithreading for the time being, unless I have A LOT of time left remaining on the assignment
*/