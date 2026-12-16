#ifndef RRS_ROUTE_EDITOR_APPLICATION_H
#define RRS_ROUTE_EDITOR_APPLICATION_H

#include <volk.h>

#include <stdbool.h>
#include <stdint.h>

typedef struct SDL_Window SDL_Window;
typedef char VkExtensionName[VK_MAX_EXTENSION_NAME_SIZE];
typedef char VkLayerName[VK_MAX_EXTENSION_NAME_SIZE];

typedef struct Application
{
    bool is_vulkan_loader_library_loaded;
    SDL_Window *window;

    VkLayerName *vk_available_instance_layer_names;
    uint32_t vk_available_instance_layer_count;
    VkExtensionName *vk_available_instance_extension_names;
    uint32_t vk_available_instance_extension_count;
    const char **vk_available_instance_extension_providers;

    const char **vk_required_instance_layer_names;
    uint32_t vk_required_instance_layer_count;
    const char **vk_required_instance_extension_names;
    uint32_t vk_required_instance_extension_count;

    const char **vk_enabled_instance_layer_names;
    uint32_t vk_enabled_instance_layer_count;
    const char **vk_enabled_instance_extension_names;
    uint32_t vk_enabled_instance_extension_count;
} Application;

bool application_init(Application *const application);

void application_destroy(Application *const application);

#endif // RRS_ROUTE_EDITOR_APPLICATION_H
