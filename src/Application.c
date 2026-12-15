#include "rrs_route_editor/Application.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_vulkan.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

bool application_init(Application *const application)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        fputs("Failed to initialize SDL\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }

    if (!SDL_Vulkan_LoadLibrary(NULL))
    {
        fputs("Failed to load Vulkan loader library\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }
    application->is_vulkan_loader_library_loaded = true;

    return true;
}

void application_destroy(Application *const application)
{
    if (application->is_vulkan_loader_library_loaded)
    {
        SDL_Vulkan_UnloadLibrary();
        application->is_vulkan_loader_library_loaded = false;
    }

    SDL_Quit();
}
