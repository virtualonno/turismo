#ifndef GTMENU_PAGE_WIDGET_H
#define GTMENU_PAGE_WIDGET_H

#include "scroll_list.h"

/* A widget on a menu page, linked in g_gtmenu_widget_list: its box, its
   scroll list and its type. */
typedef struct PageWidget {
    short x;
    short y;
    short w;
    short h;
    ScrollList *list;
    int type;
    struct PageWidget *next;
} PageWidget;

/* g_gtmenu_widget_list: the current page's widgets, appended at tail. */
typedef struct PageWidgetList {
    PageWidget *head;
    PageWidget *tail;
    PageWidget *hovered;
} PageWidgetList;

/* A widget's box as passed to page_widget_alloc: two words, (x,y) then (w,h). */
typedef struct PageWidgetBox {
    int xy;
    int wh;
} PageWidgetBox;

/* What a widget creation routine returns: the scroll list it built, or 0. */
typedef struct {
    ScrollList *list;
} CreatedList;

#endif
