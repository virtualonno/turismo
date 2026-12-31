#include "gt_config.h"
#include <sys/types.h>
#include <stdio.h>
#if !GT_LOCALE_US
#include <string.h>
#endif
#include "tuning/setting.h"
#include "gt_crt.h"
#include "../gtos_internal.h"
#include "font/font_glyph.h"
#include "font/kanji_glyph_cache.h"
#include "graphics/ordering_table.h"
#include "ui/ui_decls.h"
#include "memcard/mc_screen_state.h"

static unsigned int s_setting_new_slot_idx;
static struct SettingEntry *s_setting_records_ptr;
static struct ScrollMenuItem *s_setting_menu_entries;
static signed char *s_setting_entry_flags;
static char s_setting_ui_flags;
static char s_setting_delete_mode;
static signed char s_setting_delete_anim;
static char s_setting_name_buf[24];

#if GT_LOCALE_US
asm("\t.globl\tg_gtos_setting_new_slot_idx_us\ng_gtos_setting_new_slot_idx_us = s_setting_new_slot_idx\n"
    "\t.globl\tg_gtos_setting_data_ptr_us\ng_gtos_setting_data_ptr_us = s_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_us\ng_gtos_setting_list_entries_us = s_setting_menu_entries\n"
    "\t.globl\tg_gtos_setting_compat_flags_us\ng_gtos_setting_compat_flags_us = s_setting_entry_flags\n"
    "\t.globl\tg_gtos_setting_list_ops_us\ng_gtos_setting_list_ops_us = s_setting_ui_flags\n"
    "\t.globl\tg_gtos_setting_delete_mode_us\ng_gtos_setting_delete_mode_us = s_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_pending_flag_us\ng_gtos_setting_pending_flag_us = s_setting_delete_anim\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_setting_delete_anim\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_setting_name_buf\n");
#elif GT_LOCALE_EU
asm("\t.globl\tg_gtos_setting_new_slot_idx_eu\ng_gtos_setting_new_slot_idx_eu = s_setting_new_slot_idx\n"
    "\t.globl\tg_gtos_setting_data_ptr_eu\ng_gtos_setting_data_ptr_eu = s_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_eu\ng_gtos_setting_list_entries_eu = s_setting_menu_entries\n"
    "\t.globl\tg_gtos_setting_compat_flags_eu\ng_gtos_setting_compat_flags_eu = s_setting_entry_flags\n"
    "\t.globl\tg_gtos_setting_list_ops_eu\ng_gtos_setting_list_ops_eu = s_setting_ui_flags\n"
    "\t.globl\tg_gtos_setting_delete_mode_eu\ng_gtos_setting_delete_mode_eu = s_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_pending_flag_eu\ng_gtos_setting_pending_flag_eu = s_setting_delete_anim\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_setting_delete_anim\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_setting_name_buf\n");
#else
asm("\t.globl\tg_gtos_setting_new_slot_idx\ng_gtos_setting_new_slot_idx = s_setting_new_slot_idx\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_menu_entries\ng_gtos_setting_menu_entries = s_setting_menu_entries\n"
    "\t.globl\tg_gtos_setting_entry_flags\ng_gtos_setting_entry_flags = s_setting_entry_flags\n"
    "\t.globl\tg_gtos_setting_ui_flags\ng_gtos_setting_ui_flags = s_setting_ui_flags\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_setting_delete_anim\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_setting_name_buf\n");
#endif

void mc_setting_delete(struct SettingData *settings, int slot)
{
    int i;
    struct SettingEntry *entries = settings->entries;

    for (i = 0; i < SETTING_SLOTS; i++) {
        if (i == slot) {
            entries[i].used = 0;
        }
        if (i > slot) {
            entries[i - 1] = entries[i];
            entries[i].used = 0;
        }
    }
}

struct CarSetting {
    char bytes[96];
};

void setting_store_slot(struct SettingData *settings, int slot)
{
    struct SettingEntry *entries = settings->entries;

    *(struct CarSetting *)entries[slot].data = *(struct CarSetting *)g_gtos_current_car_setting_ptr;
    crt_strcpy(entries[slot].name, s_setting_name_buf);
    entries[slot].used = 1;
}

int setting_slot_valid(int item)
{
    return (unsigned char)(item < SETTING_SLOTS);
}

int setting_load_slot(struct SettingData *settings, int index)
{
    if (index < SETTING_SLOTS) {
        const struct SettingEntry *entries = settings->entries;
#if GT_LOCALE_US
        *(struct CarSetting *)g_gtos_current_car_setting_ptr = *(const struct CarSetting *)entries[index].data;
#else
        memcpy((void *)g_gtos_current_car_setting_ptr, entries[index].data, sizeof(entries[index].data));
#endif
        printf("====================== setting %d loaded =========================\n", index);
        return 1;
    } else {
        return 0;
    }
}


void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc((const unsigned char *)settings, 0x3860);
}

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc((const unsigned char *)settings, 0x3860)) != 0);
}

#define SETTING_DELETE_ANIM s_setting_delete_anim
#define SETTING_DELETE_MODE s_setting_delete_mode
#define SETTING_RECORDS_PTR s_setting_records_ptr
#include "tuning/setting_list_draw_status.inc"
