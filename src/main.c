#include "rrs_route_editor/Application.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdlib.h>

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    Application application = {0};
    if (!application_init(&application))
    {
        return EXIT_FAILURE;
    }

    application_destroy(&application);
    return EXIT_SUCCESS;
}
