#include "rrs_route_editor/WindowSettings.h"

#include "rrs_route_editor/xml_funcs.h"

#include <libxml/parser.h>

#include <stdbool.h>
#include <stdio.h>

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
    xmlNodePtr width_node = xml_find_node(window_node, "WIDTH");
    if (width_node == NULL)
    {
        fprintf(
            stderr,
            "Failed to find window setting \"%s\"\n",
            "WIDTH"
        );
    }
    else
    {
        xml_read_int(width_node, &window_settings->width);
        printf("%d\n", window_settings->width);
    }
}

void window_settings_destroy(WindowSettings *const window_settings)
{
    *window_settings = (WindowSettings){0};
}
