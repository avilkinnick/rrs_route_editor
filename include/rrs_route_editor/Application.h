#ifndef RRS_ROUTE_EDITOR_APPLICATION_H
#define RRS_ROUTE_EDITOR_APPLICATION_H

#include <volk.h>

#include "rrs_route_editor/Settings.h"

#include <stdbool.h>
#include <stdint.h>

typedef struct SDL_Window SDL_Window;
typedef char VkExtensionName[VK_MAX_EXTENSION_NAME_SIZE];
typedef char VkLayerName[VK_MAX_EXTENSION_NAME_SIZE];

typedef struct Application
{
    const char *base_path;
    Settings settings;

    bool is_vulkan_loader_library_loaded;
    SDL_Window *window;

    VkLayerName *vk_available_instance_layer_names;
    uint32_t vk_available_instance_layer_count;
    VkExtensionName *vk_available_instance_extension_names;
    uint32_t vk_available_instance_extension_count;
    const char **vk_available_instance_extension_providers;

    const char *const *vk_required_instance_extension_names;
    uint32_t vk_required_instance_extension_count;

    const char **vk_enabled_instance_layer_names;
    uint32_t vk_enabled_instance_layer_count;
    const char **vk_enabled_instance_extension_names;
    uint32_t vk_enabled_instance_extension_count;

    VkInstance vk_instance;
    VkDebugUtilsMessengerEXT vk_debug_messenger;
    VkPhysicalDevice *vk_physical_devices;
    uint32_t vk_physical_device_count;
    VkPhysicalDevice vk_physical_device;
    VkDevice vk_device;
} Application;

bool application_init(Application *const application);

void application_destroy(Application *const application);

#endif // RRS_ROUTE_EDITOR_APPLICATION_H
