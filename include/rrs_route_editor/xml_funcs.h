#ifndef RRS_ROUTE_EDITOR_XML_FUNCS_H
#define RRS_ROUTE_EDITOR_XML_FUNCS_H

#include <stdbool.h>

typedef struct _xmlNode *xmlNodePtr;

xmlNodePtr xml_find_node(const xmlNodePtr node, const char *const name);

bool xml_read_int(const xmlNodePtr node, int *const out);

#endif // RRS_ROUTE_EDITOR_XML_FUNCS_H
