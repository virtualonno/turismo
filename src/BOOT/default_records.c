#include "records.h"
#include "boot_internal.h"

/* Default license leaderboard seed times (in milliseconds) indexed as
 * [license class: B, A, IA][test 1..8][0 = gold, 1 = silver].
 * These seed the first two leaderboard entries; they are not the award
 * evaluation thresholds. */
int k_boot_default_record_times[3][8][2] = {
    {
        { 0x000087be, 0x00008980 },
        { 0x00006720, 0x0000684c },
        { 0x00006df6, 0x00006f54 },
        { 0x000060e0, 0x0000639c },
        { 0x00005c62, 0x00005eec },
        { 0x000066ee, 0x00006978 },
        { 0x00006496, 0x000066bc },
        { 0x0001368c, 0x00013a74 },
    },
    {
        { 0x00007e90, 0x000080e8 },
        { 0x000060b8, 0x00006270 },
        { 0x0000a730, 0x0000a8c0 },
        { 0x00009218, 0x0000959c },
        { 0x000075f8, 0x000077ec },
        { 0x00006626, 0x00006784 },
        { 0x0000733c, 0x00007918 },
        { 0x00010040, 0x000101d0 },
    },
    {
        { 0x0000f9f6, 0x0000feb0 },
        { 0x0001514e, 0x000153d8 },
        { 0x0001cc78, 0x0001d45c },
#if defined(VERSION_US) || defined(VERSION_EU)
        { 0x00013326, 0x00013a74 },
#else
        { 0x00013326, 0x000135c4 },
#endif
        { 0x00013970, 0x00013ccc },
        { 0x000159dc, 0x00015d9c },
#if defined(VERSION_US) || defined(VERSION_EU)
        { 0x0001ed7a, 0x0001fbd0 },
#else
        { 0x0001ed7a, 0x0001f2d4 },
#endif
        { 0x0001c2e4, 0x0001c778 },
    },
};

void init_default_records(SaveRecords *board)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            init_gold_silver_entries(board->license_records[i][j], k_boot_default_record_times[i][j]);
        }
    }
}

/* BOOT COMMON-bucket storage emitted from this TU to preserve link bucket order:
 * - g_boot_gtos_state: 46,048 B (0xb3e0) backing allocation (0xb3c0 B transferred
 *   to SPU 0x2000), initialized by BOOT/main.c and stored by store_gtos_state().
 * - g_boot_gtzip_unpack_buf_data: TIM unpack scratch buffer (160 KiB JP, 320 KiB
 *   US/EU), used by load_gtzip_tim(). */
GtosSpuStateBuf g_boot_gtos_state;
#if defined(VERSION_US) || defined(VERSION_EU)
char g_boot_gtzip_unpack_buf_data[0x50000];
#else
char g_boot_gtzip_unpack_buf_data[0x28000];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void init_shuffle(unsigned char *shuffle, int count);
#endif

/* The saved portion of the SPU handoff begins at the elapsed time. */
#define SAVE_OFFSET(field) (offsetof(GtosSpuState, field) - offsetof(GtosSpuState, elapsed_seconds))

void init_gtos_state_tables(void)
{
    unsigned char *save = (unsigned char *)&g_boot_gtos_state.state.elapsed_seconds;

    init_default_records((SaveRecords *)(save + SAVE_OFFSET(records)));
#if defined(VERSION_US) || defined(VERSION_EU)
    init_shuffle(save + SAVE_OFFSET(shuffle_0), 10);
    init_shuffle(save + SAVE_OFFSET(shuffle_1), 10);
#endif
}

char g_boot_ot_buf[0x100];
