#ifdef VERSION_US
struct MenuList;
extern struct MenuList s_opt_page_carousel_hdr;
extern int g_gtos_opt_subpage_edit_mode_us;
extern char g_gtos_active_options_ptr[];
extern char g_gtos_us_options_struct_buf[];
struct MenuList;
void shell_xa_play(int track_id);
void menu_list_reset(struct MenuList *list);

int options_enter_us(void)
{
    *(char *)&g_gtos_opt_subpage_edit_mode_us = 0;
    *(int *)&g_gtos_active_options_ptr = (int)g_gtos_us_options_struct_buf;
    menu_list_reset(&s_opt_page_carousel_hdr);
    shell_xa_play(7);
    return 0;
}
#endif
