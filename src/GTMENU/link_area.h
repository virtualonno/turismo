#ifndef GTMENU_LINK_AREA_H
#define GTMENU_LINK_AREA_H

/* A link area of a menu page: the link's name, its shape and its coordinates. */
#define AREA_RECT   1   /* coords: left, top, right, bottom */
#define AREA_CIRCLE 2   /* coords[0]: radius; coords[2], coords[3]: centre x, y */
#define AREA_POLY   3   /* unused polygon area shape */

union LinkAreaCoords {
    short s[4];
    unsigned short u[4];
    void *ptr[2];
} __attribute__((aligned(4)));

typedef union LinkAreaCoords LinkAreaCoords;

struct LinkArea {
    struct LinkArea *next;
    char href[32];
    int shape;
    LinkAreaCoords coords;
};

/* A named group of link areas; origin packs x in the low half, y in the high half. */
struct LinkAreaGroup {
    struct LinkAreaGroup *next;
    int origin;
    char name[32];
    struct LinkArea *head;
    struct LinkArea *tail;
};

struct LinkAreaGroupList {
    struct LinkAreaGroup *head;
    struct LinkAreaGroup *tail;
};

extern struct LinkAreaGroupList g_gtmenu_link_group_list;

void append_link_area(char *href, int shape, const LinkAreaCoords *coords);
int link_area_hit(struct LinkArea *area, int origin, int x, int y);

#endif
