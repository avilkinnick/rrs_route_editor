#include "rrs_route_editor/Settings.h"

#include <libxml/parser.h>
#include <libxml/tree.h>

#include <stdbool.h>

bool settings_init(Settings *const settings)
{
    settings->doc = xmlReadFile(
        "settings.xml",
        NULL,
        0
    );
    if (settings->doc == NULL)
    {
        fputs("Failed to open \"settings.xml\"\n", stderr);
        settings_destroy(settings);
        return false;
    }

    return true;
}

void settings_destroy(Settings *const settings)
{
    if (settings->doc != NULL)
    {
        xmlFreeDoc(settings->doc);
        settings->doc = NULL;
    }
}
