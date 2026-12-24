#include <volk.h>

#include "rrs_route_editor/Settings.h"

#include "rrs_route_editor/WindowSettings.h"
#include "rrs_route_editor/xml_funcs.h"

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xmlversion.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

void settings_init_default(Settings *const settings)
{
    window_settings_init_default(&settings->window_settings);
    settings->debug = true;
    settings->gpu_name[0] = '\0';
}

bool settings_read(
    Settings *const restrict settings,
    const char *const restrict path
)
{
    LIBXML_TEST_VERSION

    settings->doc = xmlReadFile(path, NULL, 0);
    if (settings->doc == NULL)
    {
        fprintf(stderr, "Failed to open \"%s\"\n", path);
        settings_destroy(settings);
        return false;
    }

    xmlNodePtr root = xmlDocGetRootElement(settings->doc);
    if (root == NULL)
    {
        fprintf(stderr, "\"%s\" is empty\n", path);
        settings_destroy(settings);
        return false;
    }

    const xmlNodePtr window_node = xml_find_node(root, "WINDOW");
    if (window_node == NULL)
    {
        fputs("Failed to find window settings\n", stderr);
    }
    else
    {
        window_settings_read(
            &settings->window_settings,
            window_node
        );
    }

    xml_find_and_read_bool(root, "DEBUG", &settings->debug);
    xml_find_and_read_string(
        root,
        "GPU_NAME",
        settings->gpu_name,
        VK_MAX_PHYSICAL_DEVICE_NAME_SIZE
    );

    return true;
}

void settings_destroy(Settings *const settings)
{
    settings->gpu_name[0] = '\0';
    settings->debug = false;
    window_settings_destroy(&settings->window_settings);

    if (settings->doc != NULL)
    {
        xmlFreeDoc(settings->doc);
        settings->doc = NULL;
    }
}

void settings_print(const Settings *const settings)
{
    puts("Settings:");
    window_settings_print(&settings->window_settings);
    printf("    Debug: %d\n", (int)settings->debug);
    printf("    GPU name: \"%s\"\n", settings->gpu_name);
}
