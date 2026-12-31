#include "gt_config.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"

#if GT_LOCALE_WEST
const char k_gtmenu_fallback_spec_str[] = "???";
#endif

static const char k_gtmenu_special_race_car_tsplr[];
static const char k_gtmenu_special_race_car_thvr[];
static const char k_gtmenu_special_race_car_tplr[];
static const char k_gtmenu_special_race_car_nl33r[];
static const char k_gtmenu_special_race_car_n15r[];
static const char k_gtmenu_special_race_car_mgtlr[];
static const char k_gtmenu_special_race_car_mtor[];
static const char k_gtmenu_special_race_car_hnslr[];
static const char k_gtmenu_special_race_car_herr[];
static const char k_gtmenu_special_race_car_afn7r[];
static const char k_gtmenu_special_race_car_aa7r[];
static const char k_gtmenu_special_race_car_sipxr[];
static const char k_gtmenu_special_race_car_dpgr[];
static const char k_gtmenu_special_race_car_dphr[];
static const char k_gtmenu_special_race_car_vrbr[];
static char *g_gtmenu_special_race_car_codes[16] = {
    (char *)k_gtmenu_special_race_car_tsplr, (char *)k_gtmenu_special_race_car_thvr, (char *)k_gtmenu_special_race_car_tplr, (char *)k_gtmenu_special_race_car_nl33r,
    (char *)k_gtmenu_special_race_car_n15r, (char *)k_gtmenu_special_race_car_mgtlr, (char *)k_gtmenu_special_race_car_mtor, (char *)k_gtmenu_special_race_car_hnslr,
    (char *)k_gtmenu_special_race_car_herr, (char *)k_gtmenu_special_race_car_afn7r, (char *)k_gtmenu_special_race_car_aa7r, (char *)k_gtmenu_special_race_car_sipxr,
    (char *)k_gtmenu_special_race_car_dpgr, (char *)k_gtmenu_special_race_car_dphr, (char *)k_gtmenu_special_race_car_vrbr, 0,
};

int is_special_race_car(unsigned short *car_entry)
{
    char **tbl;
    int found;
    int i;
    char *s;

    tbl = g_gtmenu_special_race_car_codes;
    found = 0;
    i = 0;
    s = car_db_get_entry(*car_entry & 0xfff);
    while (1) {
        char *entry;
        entry = tbl[i];
        if (entry == 0) {
            break;
        }
        if (strcmp(s, entry) == 0) {
            found = 1;
        }
        if (found != 0) {
            break;
        }
        i++;
    }
    return found;
}

static const char k_gtmenu_special_race_car_vrbr[8] = "v-rbr";
static const char k_gtmenu_special_race_car_dphr[8] = "d-phr";
static const char k_gtmenu_special_race_car_dpgr[8] = "d-pgr";
static const char k_gtmenu_special_race_car_sipxr[8] = "sipxr";
static const char k_gtmenu_special_race_car_aa7r[8] = "a-a7r";
static const char k_gtmenu_special_race_car_afn7r[8] = "afn7r";
static const char k_gtmenu_special_race_car_herr[8] = "h-err";
static const char k_gtmenu_special_race_car_hnslr[8] = "hnslr";
static const char k_gtmenu_special_race_car_mtor[8] = "m-tor";
static const char k_gtmenu_special_race_car_mgtlr[8] = "mgtlr";
static const char k_gtmenu_special_race_car_n15r[8] = "n-15r";
static const char k_gtmenu_special_race_car_nl33r[8] = "nl33r";
static const char k_gtmenu_special_race_car_tplr[8] = "t-plr";
static const char k_gtmenu_special_race_car_thvr[8] = "t-hvr";
static const char k_gtmenu_special_race_car_tsplr[8] = "tsplr";
#if GT_LOCALE_WEST
const char g_spec_lbl_0[8] = "LENGTH";
const char g_spec_lbl_1[8] = "WIDTH";
const char g_spec_lbl_2[8] = "HEIGHT";
const char g_spec_lbl_3[8] = "TRED.F";
const char g_spec_lbl_4[8] = "TRED.R";
const char g_spec_lbl_5[12] = "WHEELBASE";
const char g_spec_lbl_6[12] = "CURB WEIGHT";
const char g_spec_lbl_7[8] = "OUTPUT";
const char g_spec_lbl_8[8] = "TORQUE";
const char g_spec_lbl_9[12] = "SUS.STR.F";
const char g_spec_lbl_10[12] = "SUS.STR.R";
const char g_spec_lbl_11[8] = "TIRE.F";
const char g_spec_lbl_12[8] = "TIRE.R";
const char g_spec_lbl_13[16] = "DISPLACEMENT";
const char g_spec_lbl_14[12] = "ENGINE TYPE";
const char g_spec_lbl_15[12] = "ASPIRATION";
const char g_spec_lbl_16[8] = "None";
const char g_spec_lbl_17[4] = "ps";
const char g_spec_lbl_18[4] = "hp";
const char g_spec_lbl_19[4] = "kg";
const char g_spec_lbl_20[4] = "lb";
const char g_spec_lbl_21[4] = "cc";
const char g_spec_lbl_22[8] = "cu.in";
const char g_spec_lbl_23[4] = "kgm";
const char g_spec_lbl_24[4] = "Nm";
const char g_spec_lbl_25[8] = "lb.ft";
const char g_spec_lbl_26[4] = "mm";
const char g_spec_lbl_27[4] = "in";

static char k_days_label[8] = "Days";
static const char *k_spec_label_ptrs[20] = {
    g_spec_lbl_0, g_spec_lbl_1, g_spec_lbl_2, g_spec_lbl_3,
    g_spec_lbl_4, g_spec_lbl_5, g_spec_lbl_6, g_spec_lbl_7,
    g_spec_lbl_8, g_spec_lbl_9, g_spec_lbl_10, g_spec_lbl_11,
    g_spec_lbl_12, g_spec_lbl_13, g_spec_lbl_14, g_spec_lbl_15,
    g_spec_lbl_16, g_spec_lbl_17, g_spec_lbl_18, g_spec_lbl_18,
};
char *k_gtmenu_unit_kg_ptr = (char *)g_spec_lbl_19;
char *k_gtmenu_unit_lb_ptr = (char *)g_spec_lbl_20;
char *k_gtmenu_unit_cc_ptr = (char *)g_spec_lbl_21;
char *k_gtmenu_unit_cuin_ptr = (char *)g_spec_lbl_22;
char *k_gtmenu_unit_kgm_ptr = (char *)g_spec_lbl_23;
char *k_gtmenu_unit_nm_ptr = (char *)g_spec_lbl_24;
char *k_gtmenu_unit_lbft_ptr = (char *)g_spec_lbl_25;
char *k_gtmenu_unit_mm_ptr = (char *)g_spec_lbl_26;
char *k_gtmenu_unit_in_ptr = (char *)g_spec_lbl_27;
#endif
