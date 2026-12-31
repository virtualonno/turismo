#include "replay/replay_decls.h"
#include "race/game_mode.h"
#include "gt_crt.h"
#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"

/* Takes a save image read from the memory card as the game data when its checksum holds. */

int game_data_unpack(int image)
{
    int loaded;

    if (((int *)image)[0x6ba4 / 4] == calc_edc((void *)image, 0x6ba4)) {
        crt_memcpy((int)g_gtmain_save_data_buf, image, 0x6ba8);
        loaded = 1;
    } else {
        loaded = 0;
    }
    return loaded;
}


int game_data_pack(int dst_buf)
{
    int src;

    src = (int)g_gtmain_save_data_buf;
    g_gtmain_save_data_checksum = calc_edc(src, 0x6ba4);
    crt_memcpy(dst_buf, src, 0x6ba8);
    return 0x6ba8;
}

/* The bytes a replay block takes in the buffer, a multiple of four. */

int replay_block_byte_size(char *replay)
{
    return ((Replay *)replay)->length + 0x356 & -4;
}

int replay_total_byte_size(void)
{
    unsigned char *data = (unsigned char *)&g_gtmain_replay_primary_buf;
    int size = replay_block_byte_size((char *)data);
    int extra = 0;

    if (((Replay *)data)->mode == GAME_MODE_2P_BATTLE)
        extra = replay_block_byte_size((char *)(data + sizeof(Replay)));
    return size + extra;
}

/* Replay: clears a replay buffer and copies len bytes of a replay into it. */

void copy_replay_buffer(char *dst, char *src, int len)
{
    crt_memset(dst, 0, sizeof(Replay));
    crt_memcpy(dst, src, len);
}

void load_as_ghost(char *replay_buf, int unused_size)
{
    int size;

    size = replay_block_byte_size((int)replay_buf);
    copy_replay_buffer((int)g_gtmain_replay_ghost_buf, (int)replay_buf, size);
    reset_loaded_cars();
}

void load_as_replay(char *buf, int unused)
{
    int n = replay_block_byte_size(buf);
    copy_replay_buffer(g_gtmain_replay_primary_buf, buf, n);
    if (((Replay *)buf)->mode == GAME_MODE_2P_BATTLE) {
        buf += n;
        copy_replay_buffer(g_gtmain_replay_ghost_buf, buf, replay_block_byte_size(buf));
    }
}

void save_replay_buffer(char *dst)
{
    char *src = g_gtmain_replay_primary_buf;
    int n = replay_block_byte_size(src);
    crt_memcpy(dst, src, n);
    if (g_gtmain_replay_primary_event_kind == GAME_MODE_2P_BATTLE) {
        int n2 = replay_block_byte_size(g_gtmain_replay_primary_buf + sizeof(Replay));
        crt_memcpy(dst + n, g_gtmain_replay_primary_buf + sizeof(Replay), n2);
    }
}
