#include "rrs_route_editor/WindowSettings.h"

#include "rrs_route_editor/xml_funcs.h"

#include <libxml/tree.h>

#include <stdbool.h>
#include <stdio.h>

#define READ_WINDOW_SETTING(window_node, name, type, out)                      \
    do                                                                         \
    {                                                                          \
        const xmlNodePtr node = xml_find_node(window_node, name);              \
        if (node == NULL)                                                      \
        {                                                                      \
            fprintf(stderr, "Failed to find window setting \"%s\"\n", name);   \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            xml_read_##type(node, out);                                        \
        }                                                                      \
    } while(0)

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
    READ_WINDOW_SETTING(
        window_node,
        "WIDTH",
        int,
        &window_settings->width
    );
}

void window_settings_destroy(WindowSettings *const window_settings)
{
    *window_settings = (WindowSettings){0};
}
