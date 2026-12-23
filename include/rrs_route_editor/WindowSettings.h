#ifndef RRS_ROUTE_EDITOR_WINDOW_SETTINGS_H
#define RRS_ROUTE_EDITOR_WINDOW_SETTINGS_H

#include <stdbool.h>

typedef struct _xmlNode *xmlNodePtr;

typedef struct WindowSettings
{
    int width;
    int height;
    bool fullscreen;
    bool borderless;
} WindowSettings;

void window_settings_init_default(WindowSettings *const window_settings);

void window_settings_read(
    WindowSettings *const restrict window_settings,
    const xmlNodePtr restrict window_node
);

void window_settings_destroy(WindowSettings *const window_settings);

void window_settings_print(const WindowSettings *const window_settings);

#endif // RRS_ROUTE_EDITOR_WINDOW_SETTINGS_H
