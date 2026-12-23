#include "rrs_route_editor/WindowSettings.h"

#include "rrs_route_editor/xml_funcs.h"

#include <libxml/tree.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

static bool read_setting_int(
    const xmlNodePtr restrict window_node,
    const char *const restrict name,
    int *const out
);

void window_settings_init_default(WindowSettings *const window_settings)
{
    *window_settings = (WindowSettings){
        .width = 800,
        .height = 600,
        .fullscreen = false,
        .borderless = false
    };
}

void window_settings_read(
    WindowSettings *const restrict window_settings,
    const xmlNodePtr restrict window_node
)
{
    read_setting_int(window_node, "WIDTH", &window_settings->width);
    read_setting_int(
        window_node,
        "HEIGHT",
        &window_settings->height
    );

    int temp = 0;
    if (read_setting_int(window_node, "FULLSCREEN", &temp))
    {
        window_settings->fullscreen = (bool)temp;
    }
    if (read_setting_int(window_node, "BORDERLESS", &temp))
    {
        window_settings->borderless = (bool)temp;
    }
}

void window_settings_destroy(WindowSettings *const window_settings)
{
    *window_settings = (WindowSettings){0};
}

bool read_setting_int(
    const xmlNodePtr restrict window_node,
    const char *const restrict name,
    int *const out
)
{
    const xmlNodePtr node = xml_find_node(window_node, name);
    if (node == NULL)
    {
        fprintf(
            stderr,
            "Failed to find window setting \"%s\"\n",
            name
        );
        return false;
    }
    else
    {
        return xml_read_int(node, out);
    }
}
