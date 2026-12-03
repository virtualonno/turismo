#include "gtend_internal.h"
#include <sys/types.h>
#include <libcd.h>

extern unsigned char k_gtend_bin_to_bcd_table[];

unsigned int int_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        int r = number % 100;
        number /= 100;
        r = k_gtend_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}

/* Issue a CD command without waiting, remembering it and its parameter. */

extern int g_gtend_cd_last_cmd_arg;
extern unsigned char g_gtend_cd_last_cmd_op;

void cd_issue_cmd(int com, int param)
{
    g_gtend_cd_last_cmd_op = com;
    g_gtend_cd_last_cmd_arg = param;
    CdControlF(com & 0xff, param);
}
