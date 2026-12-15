#include "gt_config.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

#if GT_LOCALE_US
#include <sys/types.h>
#include <ctype.h>
#include <stdio.h>

LogoEntry k_gtmenu_us_logo_entries[] = {
    { "tm2v", 10, 5 },
    { "tm2s", 10, 5 },
    { "tsoo", 13, -46 },
    { "tsor", 13, -45 },
    { "tson", 13, -45 },
    { "nr02", 7, -33 },
    { "nr32", 9, -33 },
    { "nr33", 13, -43 },
    { "nv33", 13, -33 },
    { "nq14", 13, -44 },
    { "ns14", 13, -44 },
    { "nq23", 9, -23 },
    { "ns23", 9, -23 },
    { "nq13", 6, -23 },
    { "ns13", 6, -23 },
    { "npro", 8, -28 },
    { "npri", 13, -27 },
    { "n180", 12, -28 },
    { "nplo", 9, -28 },
    { "mgoo", 10, 0 },
    { "mgot", 10, 0 },
    { "mgto", 13, 0 },
    { "mgtt", 13, 0 },
    { "mgtm", 13, 0 },
    { "mftr", 12, -3 },
    { "mfto", 12, -18 },
    { "mmgo", 10, -33 },
    { "hnsx", 8, -8 },
    { "hnsr", 10, -49 },
    { "hpre", 9, -12 },
    { "hprv", 9, -40 },
    { "hdel", 10, -25 },
    { "hder", 10, -25 },
    { "hcvo", 11, -21 },
    { "hcfo", 11, -21 },
    { "an16", 7, -49 },
    { "av16", 8, -49 },
    { "as16", 10, -49 },
    { "afo7", 9, -48 },
    { "slgn", 11, 1 },
    { "slgw", 11, 1 },
    { "sipa", 14, -11 },
    { "sipb", 14, 15 },
    { "sipc", 14, 15 },
    { "sipd", 14, 15 },
    { "sipz", 12, 41 },
    { "sips", 13, 23 },
    { "sipw", 12, 41 },
    { "sipt", 13, 23 },
    { "ccrv", 14, -42 },
    { "ccrc", 14, -42 },
    { "cc67", 17, -6 },
    { "c-67", 17, -6 },
    { "arod", 16, -49 },
    { "a-od", 16, -49 },
    { 0, 0, 0 },
};

LogoEntry k_gtmenu_us_alt_logo_entries[] = {
    { "hnsx", 9, -8 },
    { "hnsr", 11, -8 },
    { "hpre", 11, -12 },
    { "hprv", 12, -31 },
    { "hdel", 11, -14 },
    { "hder", 11, -14 },
    { "hcvo", 11, -49 },
    { "hcfo", 11, -49 },
    { "hcrx", 9, -10 },
    { "h-rx", 9, -10 },
    { 0, 0, 0 },
};

int g_gtmenu_us_logo_index = -1;
int g_gtmenu_us_logo_shade_scale = 7;
int g_gtmenu_us_logo_alt_flag = 0;

extern char g_gtmenu_us_loaded_logo_name[];
asm("\t.globl\tg_gtmenu_car_logo_active_idx\n"
    "g_gtmenu_car_logo_active_idx = g_gtmenu_us_logo_index\n"
    "\t.globl\tk_gtmenu_us_logo_icon_col\n"
    "k_gtmenu_us_logo_icon_col = k_gtmenu_us_logo_entries + 4\n"
    "\t.globl\tk_gtmenu_us_logo_xoff_col\n"
    "k_gtmenu_us_logo_xoff_col = k_gtmenu_us_logo_entries + 6\n"
    "\t.globl\tk_gtmenu_us_alt_logo_icon_col\n"
    "k_gtmenu_us_alt_logo_icon_col = k_gtmenu_us_alt_logo_entries + 4\n"
    "\t.globl\tk_gtmenu_us_alt_logo_xoff_col\n"
    "k_gtmenu_us_alt_logo_xoff_col = k_gtmenu_us_alt_logo_entries + 6\n");
#define LOGO_ENTRIES       k_gtmenu_us_logo_entries
#define ALT_LOGO_ENTRIES   k_gtmenu_us_alt_logo_entries
#define LOGO_ACTIVE_IDX    g_gtmenu_us_logo_index
#define LOGO_SHADE_SCALE   g_gtmenu_us_logo_shade_scale
#define LOGO_ALT_FLAG      g_gtmenu_us_logo_alt_flag
#define LOADED_LOGO_NAME   g_gtmenu_us_loaded_logo_name
#define LOGO_ICON_COL      k_gtmenu_us_logo_icon_col
#define LOGO_XOFF_COL      k_gtmenu_us_logo_xoff_col
#define ALT_LOGO_ICON_COL  k_gtmenu_us_alt_logo_icon_col
#define ALT_LOGO_XOFF_COL  k_gtmenu_us_alt_logo_xoff_col
#endif

#if GT_LOCALE_EU
#include <sys/types.h>
#include <ctype.h>
#include <stdio.h>

LogoEntry k_gtmenu_eu_logo_entries[] = {
    { "tm2v", 10, 5 },
    { "tm2s", 10, 5 },
    { "tsoo", 13, -46 },
    { "tsor", 13, -45 },
    { "tson", 13, -45 },
    { "nr02", 7, -33 },
    { "nr32", 9, -33 },
    { "nr33", 13, -43 },
    { "nv33", 13, -33 },
    { "nq14", 13, -44 },
    { "ns14", 13, -44 },
    { "nq23", 9, -23 },
    { "ns23", 9, -23 },
    { "nq13", 6, -23 },
    { "ns13", 6, -23 },
    { "npro", 8, -28 },
    { "npri", 13, -27 },
    { "n180", 12, -28 },
    { "nplo", 9, -28 },
    { "mgoo", 10, 0 },
    { "mgot", 10, 0 },
    { "mgto", 13, 0 },
    { "mgtt", 13, 0 },
    { "mgtm", 13, 0 },
    { "mftr", 12, -3 },
    { "mfto", 12, -18 },
    { "mmgo", 10, -33 },
    { "hnsx", 8, -8 },
    { "hnsr", 10, -49 },
    { "hpre", 9, -12 },
    { "hprv", 9, -40 },
    { "hdel", 10, -25 },
    { "hder", 10, -25 },
    { "hcvo", 11, -21 },
    { "hcfo", 11, -21 },
    { "an16", 7, -49 },
    { "av16", 8, -49 },
    { "as16", 10, -49 },
    { "afo7", 9, -48 },
    { "slgn", 11, 1 },
    { "slgw", 11, 1 },
    { "sipa", 14, -11 },
    { "sipb", 14, 15 },
    { "sipc", 14, 15 },
    { "sipd", 14, 15 },
    { "sipz", 12, 41 },
    { "sips", 13, 23 },
    { "sipw", 12, 41 },
    { "sipt", 13, 23 },
    { "ccrv", 14, -42 },
    { "ccrc", 14, -42 },
    { "cc67", 17, -6 },
    { "c-67", 17, -6 },
    { "arod", 16, -49 },
    { "a-od", 16, -49 },
    { 0, 0, 0 },
};

LogoEntry alternateLogoEntries[] = {
    { "hnsx", 9, -8 },
    { "hnsr", 11, -8 },
    { "hpre", 11, -12 },
    { "hprv", 12, -31 },
    { "hdel", 11, -14 },
    { "hder", 11, -14 },
    { "hcvo", 11, -49 },
    { "hcfo", 11, -49 },
    { "hcrx", 9, -10 },
    { "h-rx", 9, -10 },
    { 0, 0, 0 },
};

int g_gtmenu_car_logo_active_idx = -1;
int g_gtmenu_eu_logo_shade_scale = 7;
int g_gtmenu_eu_logo_alt_flag = 0;

extern char loadedLogoName[];
asm("\t.globl\tk_gtmenu_eu_logo_icon_col\n"
    "k_gtmenu_eu_logo_icon_col = k_gtmenu_eu_logo_entries + 4\n"
    "\t.globl\tk_gtmenu_eu_logo_xoff_col\n"
    "k_gtmenu_eu_logo_xoff_col = k_gtmenu_eu_logo_entries + 6\n"
    "\t.globl\tk_gtmenu_eu_alt_logo_icon_col\n"
    "k_gtmenu_eu_alt_logo_icon_col = alternateLogoEntries + 4\n"
    "\t.globl\tk_gtmenu_eu_alt_logo_xoff_col\n"
    "k_gtmenu_eu_alt_logo_xoff_col = alternateLogoEntries + 6\n");
#define LOGO_ENTRIES       k_gtmenu_eu_logo_entries
#define ALT_LOGO_ENTRIES   alternateLogoEntries
#define LOGO_ACTIVE_IDX    g_gtmenu_car_logo_active_idx
#define LOGO_SHADE_SCALE   g_gtmenu_eu_logo_shade_scale
#define LOGO_ALT_FLAG      g_gtmenu_eu_logo_alt_flag
#define LOADED_LOGO_NAME   loadedLogoName
#define LOGO_ICON_COL      k_gtmenu_eu_logo_icon_col
#define LOGO_XOFF_COL      k_gtmenu_eu_logo_xoff_col
#define ALT_LOGO_ICON_COL  k_gtmenu_eu_alt_logo_icon_col
#define ALT_LOGO_XOFF_COL  k_gtmenu_eu_alt_logo_xoff_col
#endif

#if GT_LOCALE_WEST
int car_logo_load(const char *name)
{
    char logo[64];
    char prefix[8];
    LogoEntry *entry;
    int i;
    int unset;

    if (strcmp(name, LOADED_LOGO_NAME) == 0)
        return 0;

    LOGO_ALT_FLAG = 0;
    if (!*(unsigned char *)&g_gtmenu_lang_unit_mode && (char)tolower(name[0]) == 'h')
        LOGO_ALT_FLAG = 1;

    crt_strcpy(LOADED_LOGO_NAME, name);
    crt_strcpy(logo, name);
    logo[4] = '\0';
    crt_strcpy(prefix, logo);
    if (LOGO_ALT_FLAG) {
        crt_strcat(logo, "a.tim");
        entry = ALT_LOGO_ENTRIES;
    } else {
        crt_strcat(logo, ".tim");
        entry = LOGO_ENTRIES;
    }
    printf("load logo=%s\n", logo);
    unset = -1;
    menu_img_load_tim(logo, 0x1e60280, -1, 0x1d003c0, unset, 0);
    LOGO_ACTIVE_IDX = unset;
    for (i = 0; entry->name; ++entry, ++i) {
        if (LOGO_ACTIVE_IDX >= 0)
            return 1;
        if (strcmp(prefix, entry->name) == 0)
            LOGO_ACTIVE_IDX = i;
    }
    return 1;
}

#define LOAD_CAR_LOGO car_logo_load
struct CarDb;
void *garage_get_car(int slot_index);
int garage_get_current_car(void);
struct CarDb *car_db_get_table(int idx);

int car_logo_load_current_west(void)
{
    int logo_table;
    int loaded;
    int cur_slot;
    int car_id;

    logo_table = (int)car_db_get_table(0xd) + 0x18;
    if (garage_get_current_car() >= 0) {
        cur_slot = garage_get_current_car();
        car_id = *(unsigned short *)garage_get_car(cur_slot) & 0xfff;
        loaded = LOAD_CAR_LOGO((char *)(logo_table + (((((((car_id << 1) + car_id) << 2) + car_id) << 2) + car_id) << 3)));
    } else {
        loaded = 0;
    }
    return loaded;
}

extern int LOGO_ICON_COL;
extern int LOGO_XOFF_COL;
extern int ALT_LOGO_ICON_COL;
extern int ALT_LOGO_XOFF_COL;

void draw_logo(int ot, int spriteX, int spriteY)
{
    unsigned int packedXY;
    int offset;
    int entryValue;
    int xOffset;
    int otherOffset;
    int scale;
    int packedUV;
    int packedSize;
    int mode;
    int shade;
    short textX;
    short textY;

    packedXY = (unsigned short)spriteX | (unsigned int)(unsigned short)spriteY << 16;
    packedSize = 0x300100;
    packedUV = 0x79a8d000;
    mode = LOGO_ALT_FLAG;
    scale = 0x500;
    textX = spriteX;
    textY = spriteY;
    if (mode != 0) {
        offset = LOGO_ACTIVE_IDX << 3;
        entryValue = *(short *)((int)&ALT_LOGO_ICON_COL + offset);
        xOffset = *(short *)((int)&ALT_LOGO_XOFF_COL + offset);
    } else {
        otherOffset = LOGO_ACTIVE_IDX << 3;
        entryValue = *(short *)((int)&LOGO_ICON_COL + otherOffset);
        xOffset = *(short *)((int)&LOGO_XOFF_COL + otherOffset);
    }
    shade = scale * LOGO_SHADE_SCALE / 0x64 & 0xff;
    emit_sprt_prim(ot, packedXY, packedUV, packedSize, shade | shade << 8 | shade << 0x10 | 0x1000000);
    emit_tpage_prim(ot, 0x25f);
    if (LOGO_ACTIVE_IDX >= 0) {
        draw_menu_icon(ot, (short)(textX + xOffset), (short)textY, entryValue);
    }
}
#endif
