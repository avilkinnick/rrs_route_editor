#ifndef RRS_ROUTE_EDITOR_APPLICATION_H
#define RRS_ROUTE_EDITOR_APPLICATION_H

#include <stdbool.h>

typedef struct SDL_Window SDL_Window;

typedef struct Application
{
    bool is_vulkan_loader_library_loaded;
    SDL_Window *window;
} Application;

bool application_init(Application *const application);

void application_destroy(Application *const application);

#endif // RRS_ROUTE_EDITOR_APPLICATION_H
