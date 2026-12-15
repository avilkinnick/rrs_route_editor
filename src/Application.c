#include <volk.h>

#include "rrs_route_editor/Application.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool application_get_available_vulkan_instance_layers(
    Application *const application
);

static void application_print_available_vulkan_instance_layers(
    const Application *const application
);

static bool application_get_available_vulkan_instance_extensions(
    Application *const application
);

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

    // TODO: Make window size and flags configurable through XML
    application->window = SDL_CreateWindow(
        "RRS Route Editor",
        800,
        600,
        SDL_WINDOW_VULKAN
    );
    if (application->window == NULL)
    {
        fputs("Failed to create window\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }

    if (!application_get_available_vulkan_instance_layers(application))
    {
        application_destroy(application);
        return false;
    }

    application_print_available_vulkan_instance_layers(application);

    return true;
}

void application_destroy(Application *const application)
{
    application->vk_available_instance_extension_count = 0;
    free(application->vk_available_instance_extension_names);
    application->vk_available_instance_extension_names = NULL;

    application->vk_available_instance_layer_count = 0;
    free(application->vk_available_instance_layer_names);
    application->vk_available_instance_layer_names = NULL;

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

bool application_get_available_vulkan_instance_layers(
    Application *const application
)
{
    bool result = false;

    uint32_t layer_count = 0;
    VkLayerProperties *layer_properties = NULL;

    vkEnumerateInstanceLayerProperties(
        &layer_count,
        NULL
    );

    if (layer_count == 0)
    {
        puts("Could not find available Vulkan instance layers");
        return true;
    }

    layer_properties = malloc(sizeof(VkLayerProperties) * layer_count);
    if (layer_properties == NULL)
    {
        fputs(
            "Failed to allocate memory for "
                "Vulkan instance layer properties\n",
            stderr
        );
        goto cleanup;
    }

    vkEnumerateInstanceLayerProperties(
        &layer_count,
        layer_properties
    );

    VkLayerName **const available_layer_names =
        &application->vk_available_instance_layer_names;
    uint32_t *const available_layer_count =
        &application->vk_available_instance_layer_count;

    *available_layer_names = malloc(sizeof(VkLayerName) * layer_count);
    if (*available_layer_names == NULL)
    {
        fputs(
            "Failed to allocate memory for Vulkan instance layer names\n",
            stderr
        );
        goto cleanup;
    }

    for (uint32_t i = 0; i < layer_count; ++i)
    {
        strncpy(
            (*available_layer_names)[i],
            layer_properties[i].layerName,
            VK_MAX_EXTENSION_NAME_SIZE
        );
    }

    *available_layer_count = layer_count;

    result = true;

cleanup:
    free(layer_properties);
    layer_properties = NULL;

    return result;
}

void application_print_available_vulkan_instance_layers(
    const Application *const application
)
{
    const uint32_t layer_count =
        application->vk_available_instance_layer_count;
    const VkLayerName *const layer_names =
        application->vk_available_instance_layer_names;

    printf("Available Vulkan instance layers [%u]:\n", layer_count);
    for (uint32_t i = 0; i < layer_count; ++i)
    {
        printf("[%2u]: %s\n", i, layer_names[i]);
    }
}

bool application_get_available_vulkan_instance_extensions(
    Application *const application
)
{
    bool result = false;

    uint32_t extension_count = 0;
    uint32_t total_extension_count = 0;
    VkExtensionProperties *extension_properties = NULL;

    vkEnumerateInstanceExtensionProperties(
        NULL,
        &extension_count,
        NULL
    );
    total_extension_count += extension_count;

    const uint32_t layer_count =
        application->vk_available_instance_layer_count;
    const VkLayerName *const layer_names =
        application->vk_available_instance_layer_names;

    for (uint32_t i = 0; i < layer_count; ++i)
    {
        vkEnumerateInstanceExtensionProperties(
            layer_names[i],
            &extension_count,
            NULL
        );
        total_extension_count += extension_count;
    }

    extension_properties = malloc(
        sizeof(VkExtensionProperties) * total_extension_count
    );
    if (extension_properties == NULL)
    {
        fputs(
            "Failed to allocate memory for "
                "Vulkan instance extension properties\n",
            stderr
        );
        goto cleanup;
    }

    result = true;

cleanup:
    free(extension_properties);
    extension_properties = NULL;

    return result;
}
