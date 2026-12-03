#include "gt_screen_descriptor.h"
#include "player_pad.h"
#include "gtmain_internal.h"
#include "tune_setting.h"
#include "part_table.h"
#include "scroll_menu.h"

enum {
    PART_GROUP_SUSPENSION = 0,
    PART_GROUP_ENGINE = 1,
    PART_GROUP_DRIVETRAIN = 2
};
struct MenuSelection {
    unsigned char value;
    char pad;
    unsigned char capped;
    int item;
};

extern struct GTScreenDescriptor tune_setup_screen;
extern struct PartLabel *k_gtmain_tune_suspension_opt_tables[], *k_gtmain_tune_engine_opt_tables[], *k_gtmain_tune_drivetrain_opt_tables[], *k_gtmain_tune_aspiration_opt_tables[];
extern unsigned char k_gtmain_tune_suspension_cat_ids[], k_gtmain_tune_engine_cat_ids[], k_gtmain_tune_drivetrain_cat_ids[], k_gtmain_tune_aspiration_cat_ids[];

#if defined(VERSION_US) || defined(VERSION_EU)
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_empty[4];
#else
char g_tune_empty[4] = "";
#endif
#else
#endif

extern unsigned char k_gtmain_tune_suspension_opt_counts[8];
extern unsigned char k_gtmain_tune_engine_opt_counts[4];
extern unsigned char k_gtmain_tune_drivetrain_opt_counts[4];
extern unsigned char k_gtmain_tune_aspiration_opt_counts[4];
extern int *k_gtmain_tune_suspension_desc_tables[6];
extern int *k_gtmain_tune_engine_desc_tables[3];
extern int *k_gtmain_tune_drivetrain_desc_tables[4];
extern int *k_gtmain_tune_aspiration_desc_tables[2];
extern char *k_gtmain_tune_suspension_part_titles[6];
extern char *k_gtmain_tune_engine_part_titles[3];
extern char *k_gtmain_tune_drivetrain_part_titles[4];
extern char *k_gtmain_tune_aspiration_part_titles[2];
extern unsigned char k_gtmain_tune_suspension_icon_ids[8];
extern unsigned char k_gtmain_tune_engine_icon_ids[4];
extern unsigned char k_gtmain_tune_drivetrain_icon_ids[4];
extern unsigned char k_gtmain_tune_aspiration_icon_ids[4];

extern void tune_part_groups_refresh(void), menu_bgm_poll(void);
extern void menu_set_fade_speed(int), menu_play_sfx(int);
extern int tune_icon_menu_input(MenuCursor *menu, PadState *pad);
struct SetupPage;
extern int setup_page_select(struct SetupPage *page, PadState *pad);
struct PartSlotState;
struct PartSlot;
extern void tune_populate_part_slots(struct PartSlotState *state, struct PartSlot *slots, int slotCount, int category);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_change_parts_title[];
#else
extern char k_gtmain_jp_change_parts_title[];
#endif

struct MenuScreen g_gtmain_part_list_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_change_parts_title,
#else
    k_gtmain_jp_change_parts_title,
#endif
    tune_part_list_input,
    tune_part_list_draw,
    tune_part_list_init,
    menu_screen_noop,
    10,
};
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_pitmenu_locale_text_bank[], g_gtmain_str_skip_qualify_prompt[];
#define DETAILS_TITLE g_gtmain_pitmenu_locale_text_bank
#else
extern char k_gtmain_jp_qualify_entry_title[];
#define DETAILS_TITLE k_gtmain_jp_qualify_entry_title
#endif
static struct MenuScreen tune_details_screen = {
    0x200, DETAILS_TITLE, tune_details_input, tune_details_draw, tune_details_init, menu_screen_noop, 23,
};
asm("\t.globl g_gtmain_entry_grid_screen_desc\ng_gtmain_entry_grid_screen_desc = tune_details_screen\n"
    "\t.globl g_gtmain_entry_grid_title_ptr\ng_gtmain_entry_grid_title_ptr = tune_details_screen + 4\n");
#if defined(VERSION_US) || defined(VERSION_EU)
char *k_gtmain_drivetrain_label_table[5] = {
    g_gtmain_str_skip_qualify_prompt + 0x34, g_gtmain_str_skip_qualify_prompt + 0x3a, g_gtmain_str_skip_qualify_prompt + 0x40,
    g_gtmain_str_skip_qualify_prompt + 0x44, g_gtmain_str_skip_qualify_prompt + 0x4b,
};
#else
extern char k_gtmain_str_drivetrain_fr[], k_gtmain_str_drivetrain_ff[], k_gtmain_str_drivetrain_4wd[], k_gtmain_str_drivetrain_mr[], k_gtmain_str_drivetrain_rr[];
char *k_gtmain_drivetrain_label_table[5] = { k_gtmain_str_drivetrain_fr, k_gtmain_str_drivetrain_ff, k_gtmain_str_drivetrain_4wd, k_gtmain_str_drivetrain_mr, k_gtmain_str_drivetrain_rr };
#endif
int tune_part_summary_input(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_menu_runner_ptr;
    int result = 0;
    int index;
    int ret;
    int item;
    unsigned char value;
    unsigned char extra;
    unsigned char style;
    struct MenuSelection *menu;
    char *state;
    char *kind;

    tune_part_groups_refresh();
    menu_bgm_poll();
    menu = (struct MenuSelection *)&g_gtmain_tune_part_list_menu;
    if (input->active) {
        state = (char *)&g_gtmain_tune_submenu_state;
        if (!*state) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)&g_gtmain_change_parts_group_cursor, (PadState *)input->selection)) {
            case SCROLL_MENU_CANCEL:
                menu_play_sfx(2);
                result = 1;
                break;
            case SCROLL_MENU_NONE:
                if (input->pressed & 0x400) {
                    menu_play_sfx(1);
                    result = 5;
                    menu_stack_replace(&tune_setup_screen);
                    *state = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx(5);
                setup_page_reset((struct SetupPage *)tune_group_menu(((MenuCursor *)&g_gtmain_change_parts_group_cursor)->cursor));
                *(char *)&g_gtmain_tune_submenu_state = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_change_parts_group_cursor + 13;
            switch (ret = setup_page_select(
                        (struct SetupPage *)tune_group_menu(*kind),
                        (PadState *)input->selection)) {
            case SCROLL_MENU_CANCEL:
                goto back;
            case SCROLL_MENU_NONE:
                if (input->pressed & 0x400) {
                    menu_play_sfx(1);
                    result = 5;
                    menu_stack_replace(&tune_setup_screen);
                    *state = 0;
                } else if (input->pressed & 0x80) {
                back:
                    menu_play_sfx(3);
                    *(char *)&g_gtmain_tune_submenu_state = 0;
                }
                break;
            default:
                index = ret;
                switch (*kind) {
                case PART_GROUP_SUSPENSION:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_suspension_part_titles[index];
                    item = ((int *)k_gtmain_tune_suspension_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_suspension_desc_tables[index];
                    style = k_gtmain_tune_suspension_icon_ids[index];
                    value = k_gtmain_tune_suspension_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_suspension_cat_ids[index];
                    break;
                case PART_GROUP_ENGINE:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_engine_part_titles[index];
                    item = ((int *)k_gtmain_tune_engine_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_engine_desc_tables[index];
                    style = k_gtmain_tune_engine_icon_ids[index];
                    value = k_gtmain_tune_engine_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_engine_cat_ids[index];
                    break;
                case PART_GROUP_DRIVETRAIN:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_drivetrain_part_titles[index];
                    item = ((int *)k_gtmain_tune_drivetrain_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_drivetrain_desc_tables[index];
                    style = k_gtmain_tune_drivetrain_icon_ids[index];
                    value = k_gtmain_tune_drivetrain_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_drivetrain_cat_ids[index];
                    break;
                default:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_aspiration_part_titles[index];
                    item = ((int *)k_gtmain_tune_aspiration_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_aspiration_desc_tables[index];
                    style = k_gtmain_tune_aspiration_icon_ids[index];
                    value = k_gtmain_tune_aspiration_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_aspiration_cat_ids[index];
                    break;
                }
                tune_populate_part_slots((struct PartSlotState *)item, (struct PartSlot *)g_gtmain_tune_part_rows, value, extra);
                g_gtmain_tune_part_category_id = extra;
                menu->item = item;
                menu->value = value;
                menu->capped = value;
                menu_play_sfx(4);
                result = 3;
                menu_stack_push((struct GTScreenDescriptor *)&g_gtmain_part_list_screen_desc);
                break;
            }
        }
    }
    return result;
}

