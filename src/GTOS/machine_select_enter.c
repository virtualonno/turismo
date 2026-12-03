#include "menu_list.h"
#include "gtos_internal.h"
/* Enter handler for the Machine Selection screen. */

int arcade_car_color_count(int maker_index, int car_slot);
void carcade_select_car_slot(int car, int slot);
void machine_load_image(int car, int selected, int slot);
struct BannerSlot;
void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner);
int machine_default_color(int color_count, int color_idx, int from_start);
void carcade_queue_player_load(int bank);
void carcade_cancel_all_loads(void);
void menu_list_reset(struct MenuList *list);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_car_spec_sprite_idx_04;
extern char g_gtos_car_spec_sprite_idx_06;
extern unsigned char g_gtos_us_selected_language;
#endif

enum {
    MACHINE_SELECT_ENTER_STEP_CAR = 1
};

int machine_select_enter(void)
{
    signed char *car;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtos_us_selected_language == 0) {
        g_gtos_car_spec_sprite_idx_04 = 12;
        g_gtos_car_spec_sprite_idx_06 = 12;
    }
#endif
    car = &g_gtos_menu_cmd_maker_p1[0];
    g_gtos_car_sel_step_p1[0] = MACHINE_SELECT_ENTER_STEP_CAR;
    g_gtos_car_sel_color_count[0] = arcade_car_color_count(*car, 0);
    g_gtos_car_sel_color_idx[0] = machine_default_color(g_gtos_car_sel_color_count[0], 0, 0);
    g_gtos_car_sel_rot_angle[0] = 0xe00;
    menu_list_reset(&g_gtos_machine_select_list);
    machine_init_maker_stats(g_gtos_car_sel_p1_stats, *car);
    g_gtos_car_sel_img_slot[0] = 0;
    machine_load_image(*car, g_gtos_machine_select_list.selected, 0);
    machine_bind_banner_slot(machine_select_items, g_gtos_car_sel_p1_stats, g_gtos_machine_select_list.selected, 0);
    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    carcade_select_car_slot(0, 0);
    return 0;
}

int machine_select_return(void)
{
    int selected;

    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    selected = g_gtos_machine_select_list.selected;
    carcade_select_car_slot(selected, 0);
    return 0;
}
