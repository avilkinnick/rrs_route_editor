#include "rrs_route_editor/xml_funcs.h"

#include <libxml/tree.h>
#include <libxml/xmlstring.h>

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

xmlNodePtr xml_find_node(
    const xmlNodePtr restrict node,
    const char *const restrict name
)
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

bool xml_read_int(const xmlNodePtr restrict node, int *const restrict out)
{
    const char *const node_name = (const char *)(node->name);

    const xmlChar *const xml_content = xmlNodeGetContent(node);
    if (xml_content == NULL)
    {
        fprintf(
            stderr,
            "Failed to get content of node \"%s\"\n",
            node_name
        );
        return false;
    }

    const char *const content = (const char *)xml_content;
    char *end = NULL;
    const long temp = strtol(content, &end, 10);

    if (end == content)
    {
        fprintf(
            stderr,
            "No digits found in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        return false;
    }

    if (*end != '\0')
    {
        fprintf(
            stderr,
            "Extra symbols after number in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        return false;
    }

    if ((temp <= INT_MIN) || (temp >= INT_MAX))
    {
        fprintf(
            stderr,
            "Int range error occured in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        return false;
    }

    *out = (int)temp;
    return true;
}
