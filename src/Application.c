#include <volk.h>

#include "rrs_route_editor/Application.h"
#include "rrs_route_editor/Settings.h"
#include "rrs_route_editor/WindowSettings.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH_SIZE 4096

static bool get_available_vulkan_instance_layers(
    Application *const application
);

static void print_available_vulkan_instance_layers(
    const Application *const application
);

static bool get_available_vulkan_instance_extensions(
    Application *const application
);

static void print_available_vulkan_instance_extensions(
    const Application *const application
);

static bool get_sdl_required_vulkan_instance_extensions(
    Application *const application
);

static void print_sdl_required_vulkan_instance_extensions(
    const Application *const application
);

static bool is_vulkan_instance_layer_available(
    const Application *const restrict application,
    const char *const restrict layer_name
);

static bool is_vulkan_instance_extension_available(
    const Application *const restrict application,
    const char *const restrict extension_name
);

static bool are_required_vulkan_instance_extensions_available(
    const Application *const application
);

static bool init_enabled_vulkan_instance_layers(
    Application *const restrict application,
    const char **const restrict requested_layer_names,
    const uint32_t requested_layer_count
);

static void print_enabled_vulkan_instance_layers(
    const Application *const application
);

static bool init_enabled_vulkan_instance_extensions(
    Application *const restrict application,
    const char **const restrict requested_extension_names,
    const uint32_t requested_extension_count
);

static void print_enabled_vulkan_instance_extensions(
    const Application *const application
);

static VKAPI_ATTR VkBool32 VKAPI_CALL vk_debug_messenger_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageTypes,
    const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
    void *pUserData
);

static bool get_vulkan_physical_devices(Application *const application);

static void print_vulkan_physical_devices(
    const Application *const application
);

static bool pick_vulkan_physical_device(Application *const application);

bool application_init(Application *const application)
{
    application->base_path = SDL_GetBasePath();
    if (application->base_path == NULL)
    {
        fputs("Failed to get base application path\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }

    char settings_path[MAX_PATH_SIZE];
    snprintf(
        settings_path,
        MAX_PATH_SIZE,
        "%s%s",
        application->base_path,
        "settings.xml"
    );

    settings_init_default(&application->settings);
    settings_read(&application->settings, settings_path);
    settings_print(&application->settings);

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

    const WindowSettings *const window_settings =
        &application->settings.window_settings;

    SDL_WindowFlags window_flags = SDL_WINDOW_VULKAN;
    if (window_settings->fullscreen)
    {
        window_flags |= SDL_WINDOW_FULLSCREEN;
    }
    if (window_settings->borderless)
    {
        window_flags |= SDL_WINDOW_BORDERLESS;
    }

    application->window = SDL_CreateWindow(
        "RRS Route Editor",
        window_settings->width,
        window_settings->height,
        window_flags
    );
    if (application->window == NULL)
    {
        fputs("Failed to create window\n", stderr);
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        application_destroy(application);
        return false;
    }

    if (!get_available_vulkan_instance_layers(application))
    {
        application_destroy(application);
        return false;
    }
    print_available_vulkan_instance_layers(application);

    if (!get_available_vulkan_instance_extensions(application))
    {
        application_destroy(application);
        return false;
    }
    print_available_vulkan_instance_extensions(application);

    if (!get_sdl_required_vulkan_instance_extensions(application))
    {
        application_destroy(application);
        return false;
    }
    print_sdl_required_vulkan_instance_extensions(application);

    if (!are_required_vulkan_instance_extensions_available(application))
    {
        application_destroy(application);
        return false;
    }

    const char *debug_layer_names[1] = {
        "VK_LAYER_KHRONOS_validation"
    };
    const uint32_t debug_layer_count = 1;

    const char **requested_layer_names;
    uint32_t requested_layer_count;
    if (application->settings.debug)
    {
        requested_layer_names = debug_layer_names;
        requested_layer_count = debug_layer_count;
    }
    else
    {
        requested_layer_names = NULL;
        requested_layer_count = 0;
    }

    if (
        !init_enabled_vulkan_instance_layers(
            application,
            requested_layer_names,
            requested_layer_count
        )
    )
    {
        application_destroy(application);
        return false;
    }
    print_enabled_vulkan_instance_layers(application);

    const char *debug_extension_names[1] = {
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME
    };
    const uint32_t debug_extension_count = 1;

    const char **requested_extension_names;
    uint32_t requested_extension_count;
    if (application->settings.debug)
    {
        requested_extension_names = debug_extension_names;
        requested_extension_count = debug_extension_count;
    }
    else
    {
        requested_extension_names = NULL;
        requested_extension_count = 0;
    }

    if (
        !init_enabled_vulkan_instance_extensions(
            application,
            requested_extension_names,
            requested_extension_count
        )
    )
    {
        application_destroy(application);
        return false;
    }
    print_enabled_vulkan_instance_extensions(application);

    const VkDebugUtilsMessengerCreateInfoEXT vk_debug_messenger_create_info = {
        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
        .pNext = NULL,
        .flags = 0,
        .messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
        .messageType =
            VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
        .pfnUserCallback = vk_debug_messenger_callback,
        .pUserData = NULL
    };

    const VkApplicationInfo vk_application_info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = NULL,
        .pApplicationName = "RRS Route Editor",
        .applicationVersion = 1,
        .pEngineName = NULL,
        .engineVersion = 0,
        .apiVersion = VK_API_VERSION_1_0
    };

    const VkInstanceCreateInfo vk_instance_create_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext =
            application->settings.debug ?
                &vk_debug_messenger_create_info :
                NULL,
        .flags = 0,
        .pApplicationInfo = &vk_application_info,
        .enabledLayerCount = application->vk_enabled_instance_layer_count,
        .ppEnabledLayerNames = application->vk_enabled_instance_layer_names,
        .enabledExtensionCount =
            application->vk_enabled_instance_extension_count,
        .ppEnabledExtensionNames =
            application->vk_enabled_instance_extension_names
    };

    if (
        vkCreateInstance(
            &vk_instance_create_info,
            NULL,
            &application->vk_instance
        ) != VK_SUCCESS
    )
    {
        application_destroy(application);
        return false;
    }

    volkLoadInstance(application->vk_instance);

    if (application->settings.debug)
    {
        if (
            vkCreateDebugUtilsMessengerEXT(
                application->vk_instance,
                &vk_debug_messenger_create_info,
                NULL,
                &application->vk_debug_messenger
            ) != VK_SUCCESS
        )
        {
            application_destroy(application);
            return false;
        }
    }

    if (!get_vulkan_physical_devices(application))
    {
        application_destroy(application);
        return false;
    }
    print_vulkan_physical_devices(application);

    if (!pick_vulkan_physical_device(application))
    {
        application_destroy(application);
        return false;
    }

    // TEMP
    uint32_t queue_family_property_count;
    vkGetPhysicalDeviceQueueFamilyProperties(
        application->vk_physical_device,
        &queue_family_property_count,
        NULL
    );

    VkQueueFamilyProperties *props = malloc(
        sizeof(VkQueueFamilyProperties) * queue_family_property_count
    );
    vkGetPhysicalDeviceQueueFamilyProperties(
        application->vk_physical_device,
        &queue_family_property_count,
        props
    );

    for (uint32_t i = 0; i < queue_family_property_count; ++i)
    {
        VkQueueFamilyProperties *prop = &props[i];
        printf("count: %u\n", prop->queueCount);
        printf("flags:");
        if (prop->queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            printf(" G");
        }
        if (prop->queueFlags & VK_QUEUE_COMPUTE_BIT)
        {
            printf(" C");
        }
        if (prop->queueFlags & VK_QUEUE_TRANSFER_BIT)
        {
            printf(" T");
        }
        if (prop->queueFlags & VK_QUEUE_SPARSE_BINDING_BIT)
        {
            printf(" SB");
        }
        printf("\n");
    }
    free(props);
    // TEMP

    return true;
}

void application_destroy(Application *const application)
{
    if ((vkDestroyDevice != NULL) && (application->vk_device != NULL))
    {
        vkDestroyDevice(application->vk_device, NULL);
        application->vk_device = NULL;
    }

    application->vk_physical_device = NULL;
    application->vk_physical_device_count = 0;
    free(application->vk_physical_devices);
    application->vk_physical_devices = NULL;

    if (
        (vkDestroyDebugUtilsMessengerEXT != NULL) &&
        (application->vk_instance != NULL) &&
        (application->vk_debug_messenger != NULL)
    )
    {
        vkDestroyDebugUtilsMessengerEXT(
            application->vk_instance,
            application->vk_debug_messenger,
            NULL
        );
        application->vk_debug_messenger = NULL;
    }

    if ((vkDestroyInstance != NULL) && (application->vk_instance != NULL))
    {
        vkDestroyInstance(application->vk_instance, NULL);
        application->vk_instance = NULL;
    }

    application->vk_enabled_instance_extension_count = 0;
    free(application->vk_enabled_instance_extension_names);
    application->vk_enabled_instance_extension_names = NULL;

    application->vk_enabled_instance_layer_count = 0;
    free(application->vk_enabled_instance_layer_names);
    application->vk_enabled_instance_layer_names = NULL;

    application->vk_required_instance_extension_count = 0;
    application->vk_required_instance_extension_names = NULL;

    free(application->vk_available_instance_extension_providers);
    application->vk_available_instance_extension_providers = NULL;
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

    settings_destroy(&application->settings);
    application->base_path = NULL;
}

bool get_available_vulkan_instance_layers(Application *const application)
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
            "Failed to allocate memory for available "
                "Vulkan instance layer names\n",
            stderr
        );
        goto cleanup;
    }

    for (uint32_t i = 0; i < layer_count; ++i)
    {
        memcpy(
            (*available_layer_names)[i],
            layer_properties[i].layerName,
            VK_MAX_EXTENSION_NAME_SIZE - 1
        );
        (*available_layer_names)[i][VK_MAX_EXTENSION_NAME_SIZE - 1] = '\0';
    }

    *available_layer_count = layer_count;

    result = true;

cleanup:
    free(layer_properties);
    layer_properties = NULL;

    return result;
}

void print_available_vulkan_instance_layers(
    const Application *const application
)
{
    const uint32_t layer_count =
        application->vk_available_instance_layer_count;
    const VkLayerName *const layer_names =
        application->vk_available_instance_layer_names;

    printf(
        "Available Vulkan instance layers [%"PRIu32"]:\n",
        layer_count
    );
    for (uint32_t i = 0; i < layer_count; ++i)
    {
        printf("    [%2"PRIu32"]: \"%s\"\n", i, layer_names[i]);
    }
}

bool get_available_vulkan_instance_extensions(Application *const application)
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

    const char ***const extension_providers =
        &application->vk_available_instance_extension_providers;

    *extension_providers = malloc(
        sizeof(const char *) * total_extension_count
    );
    if (*extension_providers == NULL)
    {
        fputs(
            "Failed to allocate memory for "
                "Vulkan instance extension providers\n",
            stderr
        );
        goto cleanup;
    }

    uint32_t offset = 0;

    vkEnumerateInstanceExtensionProperties(
        NULL,
        &extension_count,
        NULL
    );
    vkEnumerateInstanceExtensionProperties(
        NULL,
        &extension_count,
        extension_properties
    );
    for (uint32_t i = 0; i < extension_count; ++i)
    {
        (*extension_providers)[i] = NULL;
    }
    offset += extension_count;

    for (uint32_t i = 0; i < layer_count; ++i)
    {
        vkEnumerateInstanceExtensionProperties(
            layer_names[i],
            &extension_count,
            NULL
        );
        vkEnumerateInstanceExtensionProperties(
            layer_names[i],
            &extension_count,
            &extension_properties[offset]
        );
        for (uint32_t j = 0; j < extension_count; ++j)
        {
            (*extension_providers)[offset + j] = layer_names[i];
        }
        offset += extension_count;
    }

    VkExtensionName **const available_extension_names =
        &application->vk_available_instance_extension_names;
    uint32_t *const available_extension_count =
        &application->vk_available_instance_extension_count;

    *available_extension_names = malloc(
        sizeof(VkExtensionName) * total_extension_count
    );
    if (*available_extension_names == NULL)
    {
        fputs(
            "Failed to allocate memory for available "
                "Vulkan instance extension names\n",
            stderr
        );
        goto cleanup;
    }

    for (uint32_t i = 0; i < total_extension_count; ++i)
    {
        memcpy(
            (*available_extension_names)[i],
            extension_properties[i].extensionName,
            VK_MAX_EXTENSION_NAME_SIZE - 1
        );
        (*available_extension_names)[i][VK_MAX_EXTENSION_NAME_SIZE - 1] = '\0';
    }

    *available_extension_count = total_extension_count;

    result = true;

cleanup:
    free(extension_properties);
    extension_properties = NULL;

    return result;
}

void print_available_vulkan_instance_extensions(
    const Application *const application
)
{
    const uint32_t extension_count =
        application->vk_available_instance_extension_count;
    const VkExtensionName *const extension_names =
        application->vk_available_instance_extension_names;
    const char *const *const extension_providers =
        application->vk_available_instance_extension_providers;

    printf(
        "Available Vulkan instance extensions [%"PRIu32"]:\n",
        extension_count
    );
    for (uint32_t i = 0; i < extension_count; ++i)
    {
        printf("    [%3"PRIu32"]: \"%s\"", i, extension_names[i]);
        if (extension_providers[i] != NULL)
        {
            printf(" (Layer: \"%s\")", extension_providers[i]);
        }
        putc('\n', stdout);
    }
}

bool get_sdl_required_vulkan_instance_extensions(
    Application *const application
)
{
    const char *const **const extension_names =
        &application->vk_required_instance_extension_names;
    uint32_t *const extension_count =
        &application->vk_required_instance_extension_count;

    *extension_names = SDL_Vulkan_GetInstanceExtensions(extension_count);
    if (*extension_names == NULL)
    {
        fputs(
            "Failed to get SDL required Vulkan instance extensions\n",
            stderr
        );
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void print_sdl_required_vulkan_instance_extensions(
    const Application *const application
)
{
    const uint32_t extension_count =
        application->vk_required_instance_extension_count;
    const char *const *const extension_names =
        application->vk_required_instance_extension_names;

    printf("SDL required extensions [%"PRIu32"]:\n", extension_count);
    for (uint32_t i = 0; i < extension_count; ++i)
    {
        printf("    [%3"PRIu32"]: \"%s\"\n", i, extension_names[i]);
    }
}

bool is_vulkan_instance_layer_available(
    const Application *const restrict application,
    const char *const restrict layer_name
)
{
    const uint32_t available_layer_count =
        application->vk_available_instance_layer_count;
    const VkLayerName *const available_layer_names =
        application->vk_available_instance_layer_names;

    for (uint32_t i = 0; i < available_layer_count; ++i)
    {
        if (
            strncmp(
                layer_name,
                available_layer_names[i],
                VK_MAX_EXTENSION_NAME_SIZE
            ) == 0
        )
        {
            return true;
        }
    }

    fprintf(
        stderr,
        "Vulkan instance layer \"%s\" is not available\n",
        layer_name
    );
    return false;
}

bool is_vulkan_instance_extension_available(
    const Application *const restrict application,
    const char *const restrict extension_name
)
{
    const uint32_t available_extension_count =
        application->vk_available_instance_extension_count;
    const VkExtensionName *const available_extension_names =
        application->vk_available_instance_extension_names;
    const char *const *const extension_providers =
        application->vk_available_instance_extension_providers;

    for (uint32_t i = 0; i < available_extension_count; ++i)
    {
        if (
            strncmp(
                extension_name,
                available_extension_names[i],
                VK_MAX_EXTENSION_NAME_SIZE
            ) != 0
        )
        {
            continue;
        }

        if (extension_providers[i] == NULL)
        {
            return true;
        }

        const uint32_t enabled_layer_count =
            application->vk_enabled_instance_layer_count;
        const char *const *const enabled_layer_names =
            application->vk_enabled_instance_layer_names;

        for (uint32_t j = 0; j < enabled_layer_count; ++j)
        {
            if (
                strncmp(
                    extension_providers[i],
                    enabled_layer_names[j],
                    VK_MAX_EXTENSION_NAME_SIZE
                ) == 0
            )
            {
                return true;
            }
        }

        fprintf(
            stderr,
            "Vulkan instance extension \"%s\" "
                "requires to enable layer \"%s\"\n",
            extension_name,
            extension_providers[i]
        );
        return false;
    }

    fprintf(
        stderr,
        "Vulkan instance extension \"%s\" is not available\n",
        extension_name
    );
    return false;
}

bool are_required_vulkan_instance_extensions_available(
    const Application *const application
)
{
    bool result = true;

    const uint32_t required_extension_count =
        application->vk_required_instance_extension_count;
    const char *const *const required_extension_names =
        application->vk_required_instance_extension_names;

    for (uint32_t i = 0; i < required_extension_count; ++i)
    {
        if (
            !is_vulkan_instance_extension_available(
                application,
                required_extension_names[i]
            )
        )
        {
            result = false;
        }
    }

    return result;
}

bool init_enabled_vulkan_instance_layers(
    Application *const restrict application,
    const char **const restrict requested_layer_names,
    const uint32_t requested_layer_count
)
{
    uint32_t layer_count = 0;

    for (uint32_t i = 0; i < requested_layer_count; ++i)
    {
        if (
            is_vulkan_instance_layer_available(
                application,
                requested_layer_names[i]
            )
        )
        {
            ++layer_count;
        }
        else
        {
            requested_layer_names[i] = NULL;
        }
    }

    if (layer_count == 0)
    {
        return true;
    }

    const char ***const enabled_layer_names =
        &application->vk_enabled_instance_layer_names;
    uint32_t *const enabled_layer_count =
        &application->vk_enabled_instance_layer_count;

    *enabled_layer_names = malloc(sizeof(const char *) * layer_count);
    if (*enabled_layer_names == NULL)
    {
        fputs(
            "Failed to allocate memory for enabled "
                "Vulkan instance layer names\n",
            stderr
        );
        return false;
    }

    layer_count = 0;

    for (uint32_t i = 0; i < requested_layer_count; ++i)
    {
        if (requested_layer_names[i] != NULL)
        {
            (*enabled_layer_names)[layer_count] = requested_layer_names[i];
            ++layer_count;
        }
    }

    *enabled_layer_count = layer_count;

    return true;
}

void print_enabled_vulkan_instance_layers(const Application *const application)
{
    const uint32_t layer_count =
        application->vk_enabled_instance_layer_count;
    const char *const *const layer_names =
        application->vk_enabled_instance_layer_names;

    printf(
        "Enabled Vulkan instance layers [%"PRIu32"]:\n",
        layer_count
    );
    for (uint32_t i = 0; i < layer_count; ++i)
    {
        printf("    [%2"PRIu32"]: \"%s\"\n", i, layer_names[i]);
    }
}

bool init_enabled_vulkan_instance_extensions(
    Application *const restrict application,
    const char **const restrict requested_extension_names,
    const uint32_t requested_extension_count
)
{
    uint32_t extension_count =
        application->vk_required_instance_extension_count;

    for (uint32_t i = 0; i < requested_extension_count; ++i)
    {
        if (
            is_vulkan_instance_extension_available(
                application,
                requested_extension_names[i]
            )
        )
        {
            ++extension_count;
        }
        else
        {
            requested_extension_names[i] = NULL;
        }
    }

    if (extension_count == 0)
    {
        return true;
    }

    const char ***const enabled_extension_names =
        &application->vk_enabled_instance_extension_names;
    uint32_t *const enabled_extension_count =
        &application->vk_enabled_instance_extension_count;

    *enabled_extension_names = malloc(
        sizeof(const char *) * extension_count
    );
    if (*enabled_extension_names == NULL)
    {
        fputs(
            "Failed to allocate memory for enabled "
                "Vulkan instance extension names\n",
            stderr
        );
        return false;
    }

    extension_count = 0;

    const uint32_t required_extension_count =
        application->vk_required_instance_extension_count;
    const char *const *const required_extension_names =
        application->vk_required_instance_extension_names;

    for (uint32_t i = 0; i < required_extension_count; ++i)
    {
        (*enabled_extension_names)[extension_count] =
            required_extension_names[i];
        ++extension_count;
    }

    for (uint32_t i = 0; i < requested_extension_count; ++i)
    {
        if (requested_extension_names[i] != NULL)
        {
            (*enabled_extension_names)[extension_count] =
                requested_extension_names[i];
            ++extension_count;
        }
    }

    *enabled_extension_count = extension_count;

    return true;
}

void print_enabled_vulkan_instance_extensions(
    const Application *const application
)
{
    const uint32_t extension_count =
        application->vk_enabled_instance_extension_count;
    const char *const *const extension_names =
        application->vk_enabled_instance_extension_names;

    printf(
        "Enabled Vulkan instance extensions [%"PRIu32"]:\n",
        extension_count
    );
    for (uint32_t i = 0; i < extension_count; ++i)
    {
        printf("    [%3"PRIu32"]: \"%s\"\n", i, extension_names[i]);
    }
}

VKAPI_ATTR VkBool32 VKAPI_CALL vk_debug_messenger_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageTypes,
    const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
    void *pUserData
)
{
    (void)pUserData;

    if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT)
    {
        fputs("[VERBOSE]", stdout);
    }
    if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
    {
        fputs("[INFO]   ", stdout);
    }
    if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
    {
        fputs("[WARNING]", stdout);
    }
    if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
    {
        fputs("[ERROR]  ", stdout);
    }

    if (messageTypes & VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT)
    {
        fputs("[GENERAL]    ", stdout);
    }
    if (messageTypes & VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT)
    {
        fputs("[VALIDATION] ", stdout);
    }
    if (messageTypes & VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT)
    {
        fputs("[PERFORMANCE]", stdout);
    }

    printf(" %s\n", pCallbackData->pMessage);

    return VK_FALSE;
}

bool get_vulkan_physical_devices(Application *const application)
{
    const VkInstance vk_instance = application->vk_instance;
    uint32_t *const physical_device_count =
        &application->vk_physical_device_count;
    VkPhysicalDevice **const physical_devices =
        &application->vk_physical_devices;

    vkEnumeratePhysicalDevices(
        vk_instance,
        physical_device_count,
        NULL
    );

    *physical_devices = malloc(
        sizeof(VkPhysicalDevice) * *physical_device_count
    );
    if (*physical_devices == NULL)
    {
        fputs(
            "Failed to allocate memory for Vulkan physical devices\n",
            stderr
        );
        return false;
    }

    vkEnumeratePhysicalDevices(
        vk_instance,
        physical_device_count,
        *physical_devices
    );

    return true;
}

void print_vulkan_physical_devices(const Application *const application)
{
    const uint32_t physical_device_count =
        application->vk_physical_device_count;
    const VkPhysicalDevice *const physical_devices =
        application->vk_physical_devices;

    printf(
        "Vulkan physical devices [%"PRIu32"]:\n",
        physical_device_count
    );
    for (uint32_t i = 0; i < physical_device_count; ++i)
    {
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(
            physical_devices[i],
            &properties
        );

        printf("    [%2"PRIu32"]:\n", i);
        printf("        Name: \"%s\"\n", properties.deviceName);
        fputs("        Type: ", stdout);
        switch (properties.deviceType)
        {
            case VK_PHYSICAL_DEVICE_TYPE_OTHER:
            {
                puts("Other");
                break;
            }
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            {
                puts("Integrated GPU");
                break;
            }
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            {
                puts("Discrete GPU");
                break;
            }
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
            {
                puts("Virtual GPU");
                break;
            }
            case VK_PHYSICAL_DEVICE_TYPE_CPU:
            {
                puts("CPU");
                break;
            }
            default:
            {
                puts("Invalid");
                break;
            }
        }
    }
}

bool pick_vulkan_physical_device(Application *const application)
{
    const uint32_t physical_device_count =
        application->vk_physical_device_count;
    const VkPhysicalDevice *const physical_devices =
        application->vk_physical_devices;
    const char *const gpu_name = application->settings.gpu_name;

    for (uint32_t i = 0; i < physical_device_count; ++i)
    {
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(
            physical_devices[i],
            &properties
        );

        if (
            strncmp(
                properties.deviceName,
                gpu_name,
                VK_MAX_PHYSICAL_DEVICE_NAME_SIZE
            ) == 0
        )
        {
            application->vk_physical_device = physical_devices[i];
            return true;
        }
    }

    fprintf(
        stderr,
        "GPU name \"%s\" is not available\n",
        gpu_name
    );
    fputs("Specify valid GPU name in \"settings.xml\"\n", stderr);
    return false;
}
