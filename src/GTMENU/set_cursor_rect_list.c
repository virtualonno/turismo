struct CursorRectListBuf {
    int count;
    int data[1];
};
struct CursorRectSetState {
    struct CursorRectListBuf *cur;
    struct CursorRectListBuf def;
};
extern int g_gtmenu_nav_rect_state;
extern int *g_gtmenu_nav_rects;
extern int g_gtmenu_nav_rect_count;

void set_cursor_rect_list(struct CursorRectListBuf *rect_list)
{
    if (rect_list != 0) {
        ((struct CursorRectSetState *)&g_gtmenu_nav_rect_state)->cur = rect_list;
        g_gtmenu_nav_rects = rect_list->data;
        g_gtmenu_nav_rect_count = rect_list->count;
    } else {
        ((struct CursorRectSetState *)&g_gtmenu_nav_rect_state)->cur = &((struct CursorRectSetState *)&g_gtmenu_nav_rect_state)->def;
        g_gtmenu_nav_rects = ((struct CursorRectSetState *)&g_gtmenu_nav_rect_state)->def.data;
        g_gtmenu_nav_rect_count = ((struct CursorRectSetState *)&g_gtmenu_nav_rect_state)->def.count;
    }
}
