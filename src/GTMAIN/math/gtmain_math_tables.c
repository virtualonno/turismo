/* CD sector-ready handler pointer, carinf.file path, and asin/atan lookup tables. */

#include "math/math_decls.h"
extern int cd_copy_sector_cb(void);
int (*g_gtmain_cd_ready_handler)(void) = cd_copy_sector_cb;
char k_gtmain_carinf_filename[12] = "carinf.file";

#include "math/trig_asin_q12.inc"

#include "math/trig_atan_q12.inc"
