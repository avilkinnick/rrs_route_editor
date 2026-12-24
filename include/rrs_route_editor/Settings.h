#ifndef RRS_ROUTE_EDITOR_SETTINGS_H
#define RRS_ROUTE_EDITOR_SETTINGS_H

#include <volk.h>

#include "rrs_route_editor/WindowSettings.h"

#include <stdbool.h>

typedef struct _xmlDoc *xmlDocPtr;

typedef struct Settings
{
    xmlDocPtr doc;

    WindowSettings window_settings;
    bool debug;
    char gpu_name[VK_MAX_PHYSICAL_DEVICE_NAME_SIZE];
} Settings;

void settings_init_default(Settings *const settings);

bool settings_read(
    Settings *const restrict settings,
    const char *const restrict path
);

void settings_destroy(Settings *const settings);

void settings_print(const Settings *const settings);

#endif // RRS_ROUTE_EDITOR_SETTINGS_H
