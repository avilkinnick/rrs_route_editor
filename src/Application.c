#include <volk.h>

#include "rrs_route_editor/Application.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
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

    if (volkInitialize() != VK_SUCCESS)
    {
        fputs("Failed to initialize volk\n", stderr);
        application_destroy(application);
        return false;
    }

    application->window = SDL_CreateWindow(
        "RRS Route Editor",
        800,
        600,
        SDL_WINDOW_VULKAN // TODO: Handle other flags
    );
    if (application->window == NULL)
    {
        fputs("Failed to create window\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }

    return true;
}

void application_destroy(Application *const application)
{
    if (application->window != NULL)
    {
        SDL_DestroyWindow(application->window);
        application->window = NULL;
    }

    if (application->is_vulkan_loader_library_loaded)
    {
        SDL_Vulkan_UnloadLibrary();
        application->is_vulkan_loader_library_loaded = false;
    }

    SDL_Quit();
}
