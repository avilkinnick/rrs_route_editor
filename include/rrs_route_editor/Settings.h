#ifndef RRS_ROUTE_EDITOR_SETTINGS_H
#define RRS_ROUTE_EDITOR_SETTINGS_H

#include "rrs_route_editor/WindowSettings.h"

#include <stdbool.h>

typedef struct _xmlDoc *xmlDocPtr;

typedef struct Settings
{
    xmlDocPtr doc;

    WindowSettings window_settings;
    bool debug;
} Settings;

void settings_init_default(Settings *const settings);

bool settings_read(
    Settings *const restrict settings,
    const char *const restrict path
);

void settings_destroy(Settings *const settings);

// TODO
// void settings_print(const Settings *const settings);

#endif // RRS_ROUTE_EDITOR_SETTINGS_H
