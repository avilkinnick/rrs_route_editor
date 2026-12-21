#include "rrs_route_editor/Settings.h"

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xmlversion.h>

#include <stdbool.h>

bool settings_read(Settings *const settings, const char *const path)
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
        fprintf(stderr, "\"%s\" is empty\n", stderr);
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
