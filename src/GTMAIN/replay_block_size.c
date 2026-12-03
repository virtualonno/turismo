#include "gtmain_internal.h"
#include "gt_crt.h"
/* The bytes a replay block takes in the buffer, a multiple of four. */

int replay_block_byte_size(char *replay)
{
    return ((unsigned short *)replay)[0x34c / 2] + 0x356 & -4;
}

int replay_total_byte_size(void)
{
    unsigned char *data = (unsigned char *)&g_gtmain_replay_primary_buf;
    int size = replay_block_byte_size((char *)data);
    int extra = 0;

    if (data[817] == 2)
        extra = replay_block_byte_size((char *)(data + 9044));
    return size + extra;
}

/* Replay: clears a replay buffer and copies len bytes of a replay into it. */

void copy_replay_buffer(char *dst, char *src, int len)
{
    crt_memset(dst, 0, 0x2354);
    crt_memcpy(dst, src, len);
}

static void load_ghost_replay_buffer(int replay_buf)
{
    int size;

    size = replay_block_byte_size(replay_buf);
    copy_replay_buffer((int)g_gtmain_replay_ghost_buf, replay_buf, size);
    reset_loaded_cars();
}
asm("\t.globl\tload_as_ghost\nload_as_ghost = load_ghost_replay_buffer\n");


void load_replay_buffer(char *buf)
{
    int n = replay_block_byte_size(buf);
    copy_replay_buffer(g_gtmain_replay_primary_buf, buf, n);
    if ((unsigned char)buf[817] == 2) {
        buf += n;
        copy_replay_buffer(g_gtmain_replay_ghost_buf, buf, replay_block_byte_size(buf));
    }
}
asm("\t.globl\tload_as_replay\nload_as_replay = load_replay_buffer\n");
