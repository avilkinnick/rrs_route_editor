#include "rrs_route_editor/WindowSettings.h"

#include "rrs_route_editor/xml_funcs.h"

#include <stdbool.h>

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
    xml_find_and_read_int(
        window_node,
        "WIDTH",
        &window_settings->width
    );
    xml_find_and_read_int(
        window_node,
        "HEIGHT",
        &window_settings->height
    );
    xml_find_and_read_bool(
        window_node,
        "FULLSCREEN",
        &window_settings->fullscreen
    );
    xml_find_and_read_bool(
        window_node,
        "BORDERLESS",
        &window_settings->borderless
    );
}

void window_settings_destroy(WindowSettings *const window_settings)
{
    *window_settings = (WindowSettings){0};
}
