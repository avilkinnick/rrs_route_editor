#ifndef RRS_ROUTE_EDITOR_XML_FUNCS_H
#define RRS_ROUTE_EDITOR_XML_FUNCS_H

#include <stdbool.h>

typedef struct _xmlNode *xmlNodePtr;

xmlNodePtr xml_find_node(
    const xmlNodePtr restrict node,
    const char *const restrict name
);

bool xml_read_int(const xmlNodePtr restrict node, int *const restrict out);

#endif // RRS_ROUTE_EDITOR_XML_FUNCS_H
