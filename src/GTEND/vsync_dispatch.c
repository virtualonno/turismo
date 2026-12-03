#include "gtend_internal.h"
#include "vsync_list.h"

unsigned int gtos_state_checksum(const unsigned char *buf, unsigned int len)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < len; i++) {
        unsigned int b = buf[i];
        unsigned int j;
        sum += b;
        sum ^= b << 8;
        for (j = 0; j < 8; j++) {
            crc <<= 1;
            if (crc & 0x10000) {
                crc ^= 0x11021;
            }
            crc |= (b >> 7) & 1;
            b <<= 1;
        }
    }
    return (crc & 0xffff) | (sum << 16);
}

/* The vertical-blank callback: runs every routine on the list, then counts
   the frame. */

extern CbNode *g_gtend_vsync_cb_list_head;

void vsync_list_dispatch_gtend(void)
{
    CbNode *node = g_gtend_vsync_cb_list_head;

    while (node != 0) {
        CbNode *next = node->next;
        if (node->fn != 0) {
            node->fn();
        }
        node = next;
    }
    g_gtend_session_vsync_ticks++;
    g_gtend_global_vsync_ticks++;
}
