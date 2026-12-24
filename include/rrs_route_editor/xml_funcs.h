#ifndef RRS_ROUTE_EDITOR_XML_FUNCS_H
#define RRS_ROUTE_EDITOR_XML_FUNCS_H

#include <stdbool.h>
#include <stddef.h>

typedef struct _xmlNode *xmlNodePtr;

xmlNodePtr xml_find_node(
    const xmlNodePtr restrict parent,
    const char *const restrict name
);

bool xml_read_int(const xmlNodePtr restrict node, int *const restrict out);

bool xml_find_and_read_int(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    int *const restrict out
);

bool xml_find_and_read_bool(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    bool *const restrict out
);

bool xml_read_string(
    const xmlNodePtr restrict node,
    char *const restrict buf,
    const size_t buf_size
);

bool xml_find_and_read_string(
    const xmlNodePtr restrict parent,
    const char *const restrict name,
    char *const restrict buf,
    const size_t buf_size
);

#endif // RRS_ROUTE_EDITOR_XML_FUNCS_H
