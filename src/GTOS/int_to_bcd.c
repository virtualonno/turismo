#include "gt_config.h"
#include "int_to_bcd.h"
static unsigned char k_gtos_bin_to_bcd_table[];

unsigned int int_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        int r = number % 100;
        number /= 100;
        r = k_gtos_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}

static unsigned char k_gtos_bin_to_bcd_table[100] = {
#include "bin_to_bcd.inc"
};

unsigned int k_gtos_mdec_vlc_table[704] = {
#include "mdec_vlc_table.inc"
};
#if GT_LOCALE_JP
extern char g_gtos_cd_cached_dir_path[];
int g_gtos_iso_cached_file_lba = -1;
void *g_gtos_iso_path_cursor_ptr = g_gtos_cd_cached_dir_path;
int g_gtos_iso_dir_meta_ptr = 0;
#endif
