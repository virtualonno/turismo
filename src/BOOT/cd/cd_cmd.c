#include "../boot_internal.h"
#include <sys/types.h>
#include <libcd.h>
#include "graphics/graphics_decls.h"

/* Converts an unsigned integer to packed BCD, two digits per byte, a byte at a time. */

/* Entry n is n as two BCD digits. */

#define BIN_TO_BCD_STATIC
#define BIN_TO_BCD_TABLE bcd_table
#include "math/bin_to_bcd.inc"
#undef BIN_TO_BCD_TABLE
#undef BIN_TO_BCD_STATIC

unsigned int uint_to_bcd(unsigned int value)
{
    int shift = 0;
    unsigned int res = 0;

    while (value != 0 && shift < 32) {
        int pair = value % 100;
        value /= 100;
        pair = bcd_table[pair] << shift;
        res |= pair;
        shift += 8;
    }
    return res;
}

/* Issues a CD-ROM command without waiting, remembering it and its parameter. */


void cd_issue_cmd(int com, int param)
{
    g_boot_cd_com = com;
    g_boot_cd_param = param;
    CdControlF(com & 0xff, param);
}

/* CD sync callback while idle: keeps the interrupt and result, and resets
   the disc state when the result shows the shell open. */


void cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_boot_cd_intr_status = intr;
    status = *result;
    g_boot_cd_result = status;
    status &= 0x10;
    if (status != 0) {
        cd_reset_disc_state();
    }
}
