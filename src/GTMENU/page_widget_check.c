struct PageWidgetState {
    int pad[3];
    int flags;
};
void page_widget_get_active();

static int page_widget_check_active(struct PageWidgetState *widget)
{
    int ret = 0;

    if ((widget->flags & 0xf0) == 0) {
        __asm__("" : "=r"(ret) : "0"(ret));
        page_widget_get_active(widget);
        return ret;
    }
    return 0;
}
