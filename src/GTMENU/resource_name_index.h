/* Index of names in a newline-delimited menu resource list. */
#ifndef GTMENU_RESOURCE_NAME_INDEX_H
#define GTMENU_RESOURCE_NAME_INDEX_H

typedef struct ResourceNameIndex {
    int count;
    int unused; /* Four bytes; nothing reads them. */
    char *lines[1]; /* Backing storage extends this array. */
} ResourceNameIndex;

/* The image and page archives each reserve 1200 name pointers. */
typedef union {
    ResourceNameIndex index;
    struct { int count, unused; char *lines[1200]; } storage;
} MenuResourceNames;

extern ResourceNameIndex g_gtmenu_html_name_index;

void build_resource_name_index(ResourceNameIndex *index, char *buf);
int find_resource_name(ResourceNameIndex *index, char *name);

#endif
