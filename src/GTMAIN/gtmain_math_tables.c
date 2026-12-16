/* CD sector-ready handler pointer, carinf.file path, and asin/atan lookup tables. */

#include "gtmain_math_tables.h"
extern int cd_copy_sector_cb(void);
int (*g_gtmain_cd_ready_handler)(void) = cd_copy_sector_cb;
char k_gtmain_carinf_filename[12] = "carinf.file";

short k_asin_q12_table[4098] = {
#include "trig_asin_q12.inc"
};

short k_atan_q12_table[4098] = {
#include "trig_atan_q12.inc"
};
