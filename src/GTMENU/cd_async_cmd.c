#include <sys/types.h>
#include <libcd.h>
#include "gtmenu_internal.h"
#include "cd_async_cmd.h"

extern unsigned char k_boot_bin_to_bcd_table[];

unsigned int uint_to_bcd(unsigned int decimal)
{
    int shift = 0;
    unsigned int res = 0;

    while (decimal != 0 && shift < 32) {
        int r = decimal % 100;
        decimal /= 100;
        r = k_boot_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}

/* CD: issues a libcd command without waiting, keeping the command and its parameter. */

extern u_char *g_gtmenu_cd_last_cmd_param;
extern u_char g_gtmenu_cd_last_cmd_code;

void cd_send_cmd_async(int com, u_char *param)
{
    g_gtmenu_cd_last_cmd_code = com;
    g_gtmenu_cd_last_cmd_param = param;
    CdControlF(com, param);
}

/* CD: sets where a read goes and its length in whole words; returns the 2048-byte sectors it spans. */

int cd_set_read_buffer(char *dst, int size)
{
    unsigned int bytes;

    bytes = size + 3 & -4;
    g_gtmenu_cd_read_bytes_rem = bytes;
    g_gtmenu_cd_read_dst_ptr = dst;
    return (bytes + 0x7ff) >> 11;
}
