#include "rrs_route_editor/xml_funcs.h"

#include <libxml/tree.h>
#include <libxml/xmlmemory.h>
#include <libxml/xmlstring.h>

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static xmlNodePtr xml_find_node_recursive(
    const xmlNodePtr restrict parent,
    const char *const restrict name
);

xmlNodePtr xml_find_node(
    const xmlNodePtr restrict parent,
    const char *const restrict name
)
{
    const xmlNodePtr found = xml_find_node_recursive(parent, name);
    if (found == NULL)
    {
        fprintf(
            stderr,
            "Failed to find node \"%s\" in node \"%s\"\n",
            name,
            (const char *)(parent->name)
        );
    }

    return found;
}

bool xml_read_int(const xmlNodePtr restrict node, int *const restrict out)
{
    bool result = false;

    const char *const node_name = (const char *)(node->name);

    xmlChar *xml_content = xmlNodeGetContent(node);
    if (xml_content == NULL)
    {
        fprintf(
            stderr,
            "Failed to get content of node \"%s\"\n",
            node_name
        );
        goto cleanup;
    }

    const char *const content = (const char *)xml_content;
    char *end = NULL;
    errno = 0;
    const long temp = strtol(content, &end, 10);

    if (end == content)
    {
        fprintf(
            stderr,
            "No digits found in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        goto cleanup;
    }

    if (errno == ERANGE)
    {
        fprintf(
            stderr,
            "Long range error occured in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        goto cleanup;
    }

    if (*end != '\0')
    {
        fprintf(
            stderr,
            "Extra symbols after number in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        goto cleanup;
    }

    if ((temp < INT_MIN) || (temp > INT_MAX))
    {
        fprintf(
            stderr,
            "Int range error occured in node \"%s\": \"%s\"\n",
            node_name,
            content
        );
        goto cleanup;
    }

    *out = (int)temp;
    result = true;

cleanup:
    if (xml_content != NULL)
    {
        xmlFree(xml_content);
        xml_content = NULL;
    }

    return result;
}

bool xml_find_and_read_int(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    int *const restrict out
)
{
    const char *const parent_name = (const char *)(parent->name);

    const xmlNodePtr node = xml_find_node(parent, name);
    if (node == NULL)
    {
        fprintf(
            stderr,
            "Failed to find node \"%s\" in node \"%s\"\n",
            name,
            parent_name
        );
        return false;
    }
    else
    {
        return xml_read_int(node, out);
    }
}

bool xml_find_and_read_bool(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    bool *const restrict out
)
{
    int temp = 0;
    if (xml_find_and_read_int(parent, name, &temp))
    {
        *out = (bool)temp;
        return true;
    }

    return false;
}

bool xml_read_string(
    const xmlNodePtr restrict node,
    char *const restrict buf,
    const size_t buf_size
)
{
    const char *const node_name = (const char *)(node->name);

    xmlChar *xml_content = xmlNodeGetContent(node);
    if (xml_content == NULL)
    {
        fprintf(
            stderr,
            "Failed to get content of node \"%s\"\n",
            node_name
        );
        return false;
    }

    memcpy(buf, xml_content, buf_size - 1);
    buf[buf_size - 1] = '\0';

    xmlFree(xml_content);
    xml_content = NULL;

    return true;
}

bool xml_find_and_read_string(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    char *const restrict buf,
    const size_t buf_size
)
{
    const char *const parent_name = (const char *)(parent->name);

    const xmlNodePtr node = xml_find_node(parent, name);
    if (node == NULL)
    {
        fprintf(
            stderr,
            "Failed to find node \"%s\" in node \"%s\"\n",
            name,
            parent_name
        );
        return false;
    }
    else
    {
        return xml_read_string(node, buf, buf_size);
    }
}

xmlNodePtr xml_find_node_recursive(
    const xmlNodePtr restrict parent,
    const char *const restrict name
)
{
    for (xmlNodePtr node = parent; node != NULL; node = node->next)
    {
        if (
            (node->type == XML_ELEMENT_NODE) &&
            xmlStrEqual(BAD_CAST name, node->name)
        )
        {
            return node;
        }

        const xmlNodePtr found = xml_find_node_recursive(
            node->children,
            name
        );
        if (found != NULL)
        {
            return found;
        }
    }

    return NULL;
}
