#include "gtos_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)

int cd_load_file_retry(char *path, int buf, int size, int out_len);
int replay_archive_load_by_name(int replay, char *name, int output);
int crt_sprintf_gtos_alias(char *, const char *, ...);

void start_demo(void)
{
    char name[32];
#if defined(VERSION_US)
    int replay = cd_load_file_retry("replay.dat", (int)g_gtos_us_shared_scratch_buf, 0, 0);
#else
    int replay = cd_load_file_retry("replay.dat", (int)g_gtos_eu_shared_scratch_buf, 0, 0);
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
