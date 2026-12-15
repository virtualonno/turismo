#include "gt_config.h"
#include "gtos_internal.h"

#if GT_LOCALE_WEST

void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
int replay_archive_load_by_name(int replay, char *name, int output);
int crt_sprintf_gtos_alias(char *, const char *, ...);

void start_demo(void)
{
    char name[32];
#if GT_LOCALE_US
    int replay = (int)cd_load_file_retry("replay.dat", g_gtos_us_shared_scratch_buf, 0, 0);
#else
    int replay = (int)cd_load_file_retry("replay.dat", g_gtos_eu_shared_scratch_buf, 0, 0);
#endif
    unsigned char *launch = (unsigned char *)&g_gtos_exec_launch_kind;
    unsigned char *demo = launch - 27574;

    crt_sprintf_gtos_alias(name, "Demo %d", ++(*demo));
    if (!replay_archive_load_by_name(replay, name, replay + 0x20000)) {
        *demo = 0;
    } else {
        *launch = 4;
        exec_program(2);
    }
}

#endif
