#include "gt_crt.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
typedef struct {
    const char *name;
    int value;
} MenuEntry;

const char k_gtmenu_car_logo_prefix_ccrc[8] = "ccrc";
const char k_gtmenu_car_logo_prefix_ccrv[8] = "ccrv";
const char k_gtmenu_car_logo_prefix_sipt[8] = "sipt";
const char k_gtmenu_car_logo_prefix_sipw[8] = "sipw";
const char k_gtmenu_car_logo_prefix_sips[8] = "sips";
const char k_gtmenu_car_logo_prefix_sipz[8] = "sipz";
const char k_gtmenu_car_logo_prefix_sipd[8] = "sipd";
const char k_gtmenu_car_logo_prefix_sipc[8] = "sipc";
const char k_gtmenu_car_logo_prefix_sipb[8] = "sipb";
const char k_gtmenu_car_logo_prefix_sipa[8] = "sipa";
const char k_gtmenu_car_logo_prefix_slgw[8] = "slgw";
const char k_gtmenu_car_logo_prefix_slgn[8] = "slgn";
const char k_gtmenu_car_logo_prefix_afo7[8] = "afo7";
const char k_gtmenu_car_logo_prefix_as16[8] = "as16";
const char k_gtmenu_car_logo_prefix_av16[8] = "av16";
const char k_gtmenu_car_logo_prefix_an16[8] = "an16";
const char k_gtmenu_car_logo_prefix_hcfo[8] = "hcfo";
const char k_gtmenu_car_logo_prefix_hcvo[8] = "hcvo";
const char k_gtmenu_car_logo_prefix_hder[8] = "hder";
const char k_gtmenu_car_logo_prefix_hdel[8] = "hdel";
const char k_gtmenu_car_logo_prefix_hprv[8] = "hprv";
const char k_gtmenu_car_logo_prefix_hpre[8] = "hpre";
const char k_gtmenu_car_logo_prefix_hnsr[8] = "hnsr";
const char k_gtmenu_car_logo_prefix_hnsx[8] = "hnsx";
const char k_gtmenu_car_logo_prefix_mmgo[8] = "mmgo";
const char k_gtmenu_car_logo_prefix_mfto[8] = "mfto";
const char k_gtmenu_car_logo_prefix_mftr[8] = "mftr";
const char k_gtmenu_car_logo_prefix_mgtm[8] = "mgtm";
const char k_gtmenu_car_logo_prefix_mgtt[8] = "mgtt";
const char k_gtmenu_car_logo_prefix_mgto[8] = "mgto";
const char k_gtmenu_car_logo_prefix_mgot[8] = "mgot";
const char k_gtmenu_car_logo_prefix_mgoo[8] = "mgoo";
const char k_gtmenu_car_logo_prefix_nplo[8] = "nplo";
const char k_gtmenu_car_logo_prefix_n180[8] = "n180";
const char k_gtmenu_car_logo_prefix_npri[8] = "npri";
const char k_gtmenu_car_logo_prefix_npro[8] = "npro";
const char k_gtmenu_car_logo_prefix_ns13[8] = "ns13";
const char k_gtmenu_car_logo_prefix_nq13[8] = "nq13";
const char k_gtmenu_car_logo_prefix_ns23[8] = "ns23";
const char k_gtmenu_car_logo_prefix_nq23[8] = "nq23";
const char k_gtmenu_car_logo_prefix_ns14[8] = "ns14";
const char k_gtmenu_car_logo_prefix_nq14[8] = "nq14";
const char k_gtmenu_car_logo_prefix_nv33[8] = "nv33";
const char k_gtmenu_car_logo_prefix_nr33[8] = "nr33";
const char k_gtmenu_car_logo_prefix_nr32[8] = "nr32";
const char k_gtmenu_car_logo_prefix_nr02[8] = "nr02";
const char k_gtmenu_car_logo_prefix_tson[8] = "tson";
const char k_gtmenu_car_logo_prefix_tsor[8] = "tsor";
const char k_gtmenu_car_logo_prefix_tsoo[8] = "tsoo";
const char k_gtmenu_car_logo_prefix_tm2s[8] = "tm2s";
const char k_gtmenu_car_logo_prefix_tm2v[8] = "tm2v";
MenuEntry g_gtmenu_car_logo_table_jp[52] = {
    { (void *)&k_gtmenu_car_logo_prefix_tm2v, 327690 },
    { (void *)&k_gtmenu_car_logo_prefix_tm2s, 327690 },
    { (void *)&k_gtmenu_car_logo_prefix_tsoo, -3014643 },
    { (void *)&k_gtmenu_car_logo_prefix_tsor, -2949107 },
    { (void *)&k_gtmenu_car_logo_prefix_tson, -2949107 },
    { (void *)&k_gtmenu_car_logo_prefix_nr02, -2162681 },
    { (void *)&k_gtmenu_car_logo_prefix_nr32, -2162679 },
    { (void *)&k_gtmenu_car_logo_prefix_nr33, -2818035 },
    { (void *)&k_gtmenu_car_logo_prefix_nv33, -2162675 },
    { (void *)&k_gtmenu_car_logo_prefix_nq14, -2883571 },
    { (void *)&k_gtmenu_car_logo_prefix_ns14, -2883571 },
    { (void *)&k_gtmenu_car_logo_prefix_nq23, -1507319 },
    { (void *)&k_gtmenu_car_logo_prefix_ns23, -1507319 },
    { (void *)&k_gtmenu_car_logo_prefix_nq13, -1507322 },
    { (void *)&k_gtmenu_car_logo_prefix_ns13, -1507322 },
    { (void *)&k_gtmenu_car_logo_prefix_npro, -1835000 },
    { (void *)&k_gtmenu_car_logo_prefix_npri, -1769459 },
    { (void *)&k_gtmenu_car_logo_prefix_n180, -1834996 },
    { (void *)&k_gtmenu_car_logo_prefix_nplo, -1834999 },
    { (void *)&k_gtmenu_car_logo_prefix_mgoo, 10 },
    { (void *)&k_gtmenu_car_logo_prefix_mgot, 10 },
    { (void *)&k_gtmenu_car_logo_prefix_mgto, 13 },
    { (void *)&k_gtmenu_car_logo_prefix_mgtt, 13 },
    { (void *)&k_gtmenu_car_logo_prefix_mgtm, 13 },
    { (void *)&k_gtmenu_car_logo_prefix_mftr, -196596 },
    { (void *)&k_gtmenu_car_logo_prefix_mfto, -1179636 },
    { (void *)&k_gtmenu_car_logo_prefix_mmgo, -2162678 },
    { (void *)&k_gtmenu_car_logo_prefix_hnsx, -524280 },
    { (void *)&k_gtmenu_car_logo_prefix_hnsr, -3211254 },
    { (void *)&k_gtmenu_car_logo_prefix_hpre, -786423 },
    { (void *)&k_gtmenu_car_logo_prefix_hprv, -2621431 },
    { (void *)&k_gtmenu_car_logo_prefix_hdel, -1638390 },
    { (void *)&k_gtmenu_car_logo_prefix_hder, -1638390 },
    { (void *)&k_gtmenu_car_logo_prefix_hcvo, -1376245 },
    { (void *)&k_gtmenu_car_logo_prefix_hcfo, -1376245 },
    { (void *)&k_gtmenu_car_logo_prefix_an16, -3211257 },
    { (void *)&k_gtmenu_car_logo_prefix_av16, -3211256 },
    { (void *)&k_gtmenu_car_logo_prefix_as16, -3211254 },
    { (void *)&k_gtmenu_car_logo_prefix_afo7, -3145719 },
    { (void *)&k_gtmenu_car_logo_prefix_slgn, 65547 },
    { (void *)&k_gtmenu_car_logo_prefix_slgw, 65547 },
    { (void *)&k_gtmenu_car_logo_prefix_sipa, -720882 },
    { (void *)&k_gtmenu_car_logo_prefix_sipb, 983054 },
    { (void *)&k_gtmenu_car_logo_prefix_sipc, 983054 },
    { (void *)&k_gtmenu_car_logo_prefix_sipd, 983054 },
    { (void *)&k_gtmenu_car_logo_prefix_sipz, 2686988 },
    { (void *)&k_gtmenu_car_logo_prefix_sips, 1507341 },
    { (void *)&k_gtmenu_car_logo_prefix_sipw, 2686988 },
    { (void *)&k_gtmenu_car_logo_prefix_sipt, 1507341 },
    { (void *)&k_gtmenu_car_logo_prefix_ccrv, -2752498 },
    { (void *)&k_gtmenu_car_logo_prefix_ccrc, -2752498 },
    { 0, 0 },
};
int g_gtmenu_car_logo_active_idx = -1;
int g_gtmenu_car_logo_brightness = 7;
short g_gtmenu_carinfo_more_ret_page = 0;
short g_gtmenu_carinfo_more_option = 0;
const unsigned short *g_gtmenu_carinfo_more_car = 0;
extern char g_gtmenu_jp_loaded_logo_name[];

void menu_img_load_tim(int, int, int, int, int, int);

int car_logo_load(const char *name)
{
    char filename[64];
    char prefix[8];
    MenuEntry *entry;
    int i;

    if (strcmp(name, g_gtmenu_jp_loaded_logo_name) == 0)
        return 0;
    crt_strcpy(g_gtmenu_jp_loaded_logo_name, name);
    crt_strcpy(filename, name);
    filename[4] = '\0';
    crt_strcpy(prefix, filename);
    crt_strcat(filename, ".tim");
    menu_img_load_tim((int)filename, 0x1e60280, -1, 0x1d003c0, -1, 0);
    g_gtmenu_car_logo_active_idx = -1;
    entry = g_gtmenu_car_logo_table_jp;
    i = 0;
    while (entry->name != 0) {
        if (g_gtmenu_car_logo_active_idx >= 0)
            return 1;
        if (strcmp(prefix, entry->name) == 0)
            g_gtmenu_car_logo_active_idx = i;
        entry++;
        i++;
    }
    return 1;
}
asm("\t.globl\tg_gtmenu_car_logo_offsets_jp\ng_gtmenu_car_logo_offsets_jp = g_gtmenu_car_logo_table_jp + 4\n");
#endif

struct CarDb;
void *garage_get_car(int slot_index);
int garage_get_current_car(void);
struct CarDb *car_db_get_table(int idx);
int car_logo_load(const char *name);

int car_logo_load_current(void)
{
    int logo_table;
    int v2;
    int v3;
    int v4;

    logo_table = (int)car_db_get_table(0xd) + 0x18;
    if (garage_get_current_car() >= 0) {
        v3 = garage_get_current_car();
        v4 = *(unsigned short *)garage_get_car(v3) & 0xfff;
        v2 = car_logo_load((const char *)(logo_table + (((v4 << 3) - v4) << 6)));
    } else {
        v2 = 0;
    }
    return v2;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
typedef struct {
    short value;
    short xOffset;
    int pad;
} CarLogoPlacementEntry;
extern CarLogoPlacementEntry g_gtmenu_car_logo_offsets_jp[];
extern int g_gtmenu_car_logo_active_idx;
extern int g_gtmenu_car_logo_brightness;
void draw_menu_icon();
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);
void *emit_sprt_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_logo(int ot, int spriteX, int spriteY)
{
    int shade;
    int offset;
    int entryValue;
    int xOffset;
    short textX;
    short textY;

    textX = spriteX;
    textY = spriteY;
    offset = g_gtmenu_car_logo_active_idx;
    entryValue = g_gtmenu_car_logo_offsets_jp[offset].value;
    xOffset = g_gtmenu_car_logo_offsets_jp[offset].xOffset;
    shade = 1280;
    shade = g_gtmenu_car_logo_brightness * shade;
    shade = (shade / 100) & 0xff;
    emit_sprt_prim(ot, (unsigned short)textX | (textY << 16), 0x79a8d000, 0x300100, shade | (shade << 8) | (shade << 16) | 0x1000000);
    emit_tpage_prim(ot, 607);
    if (g_gtmenu_car_logo_active_idx >= 0) {
        draw_menu_icon(ot, (short)(textX + xOffset), textY, entryValue);
    }
}
#endif
