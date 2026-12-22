#include "rrs_route_editor/Settings.h"

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xmlstring.h>
#include <libxml/xmlversion.h>

#include <stdbool.h>

static xmlNodePtr xml_find_node(const xmlNodePtr node, const char *const name);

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
        fprintf(stderr, "\"%s\" is empty\n", path);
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

xmlNodePtr xml_find_node(const xmlNodePtr node, const char *const name)
{
    for (xmlNodePtr curr = node; curr != NULL; curr = curr->next)
    {
        if (
            (curr->type == XML_ELEMENT_NODE) &&
            xmlStrEqual(BAD_CAST name, curr->name)
        )
        {
            return curr;
        }

        const xmlNodePtr found = xml_find_node(curr->children, name);
        if (found != NULL)
        {
            return found;
        }
    }

    return NULL;
}
