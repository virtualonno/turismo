/* Japan's attract demo: plays the next "Demo %d" replay from replay.dat in gtmain.exe. */
#include "gt_config.h"
#include "gtos_internal.h"

#if GT_LOCALE_JP
#include "start_kind.h"

extern unsigned char g_gtos_demo_replay_idx;

void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
int replay_archive_load_by_name(int, char *, int);
int crt_sprintf_gtos_alias(char *, const char *, ...);
int exec_program(int);

void start_demo(void)
{
    char name[32];
    int replay = (int)cd_load_file_retry("replay.dat", g_gtos_jp_shared_scratch_buf, 0, 0);

    for (;;) {
        crt_sprintf_gtos_alias(name, "Demo %d", ++g_gtos_demo_replay_idx);
        if (replay_archive_load_by_name(replay, name, replay + 0x20000))
            break;
        g_gtos_demo_replay_idx = 0;
    }
    g_gtos_exec_launch_kind = START_REPLAY;
    exec_program(2);
}

#endif
