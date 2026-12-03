#if defined(VERSION_US) || defined(VERSION_EU)
#include <stdio.h>
#include <string.h>
#include "memory_card_state.h"

#ifdef VERSION_US
const char k_gtos_lang_screen_empty_title_us[8] = "";
#else
const char k_gtos_lang_screen_empty_title_us[8] = "";
#endif
extern unsigned short g_mc_port_state;
extern struct MemoryCardState g_gtos_mc_op_ctx;
/* Declare the full 1200-byte size of the external memory-card state block. */
asm("\t.extern\tg_gtos_mc_op_ctx, 1200\n");
int mc_step(void);

enum {
    AL_MC_STAT_BUSY = 0,
    AL_MC_STAT_OK = 1,
    AL_MC_STAT_ERROR = 2,
    AL_MC_STAT_NO_CARD = 3,
    AL_MC_STAT_NEW_CARD = 4,
    AL_MC_STAT_UNFORMATTED = 5
};

enum {
    AL_STAGE_INIT_SLOT = 0,
    AL_STAGE_FIND_FILE = 1,
    AL_STAGE_LOAD_FILE = 2,
    AL_STAGE_FINISH = 3
};

void auto_load_poll_card(void)
{
    int status;
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    mc_step();
    status = g_mc_port_state;
    switch (status) {
    case AL_MC_STAT_BUSY: break;
    case AL_MC_STAT_OK: card->status = status; break;
    case AL_MC_STAT_ERROR: card->status = status; break;
    case AL_MC_STAT_NO_CARD: card->status = status; break;
    case AL_MC_STAT_NEW_CARD: card->status = status; break;
    case AL_MC_STAT_UNFORMATTED: card->status = status; break;
    }
}

#ifdef VERSION_US
extern int g_gtos_autoload_timer_us, g_gtos_autoload_step_us;
extern unsigned char g_gtos_autoload_result_us;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_us)
#define AL_RESULT g_gtos_autoload_result_us
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_us)
#else
extern int g_gtos_autoload_timer_us, g_gtos_autoload_step_us;
extern unsigned char g_gtos_autoload_result_eu;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_us)
#define AL_RESULT g_gtos_autoload_result_eu
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_us)
#endif

#define MC g_gtos_mc_op_ctx

void auto_load_poll_card(void);
void mc_select_port(int);
struct DIRENTRY;
int mc_list_files(struct DIRENTRY *);
void mc_clear_save_buffer(void);
int mc_read_blocks(int, const char *, void *, int);
int game_data_unpack(int);
void apply_volume(void);

int auto_load_step(void)
{
    int ret = 1;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;
    const char *error;
    int i;

    if (AL_TIMER) {
        AL_TIMER--;
        return AL_RESULT;
    }

    switch (AL_STEP) {
    case AL_STAGE_INIT_SLOT:
        MC.port = 0;
        mc_select_port(0);
        mc_step();
        AL_STEP = AL_STAGE_FIND_FILE;
        MC.status = AL_MC_STAT_BUSY;
        printf("AUTO LOAD : set slot 1\n");
        break;
    case AL_STAGE_FIND_FILE:
        auto_load_poll_card();
        switch (MC.status) {
        case AL_MC_STAT_ERROR:
        case AL_MC_STAT_NO_CARD:
        case AL_MC_STAT_UNFORMATTED:
            printf("AUTO LOAD : not OK slot 1(check).\n");
            error = "AUTO LOAD : not OK slot 1.\n";
            ret = 1;
            AL_STEP = AL_STAGE_FINISH;
            AL_RESULT = ret;
            AL_TIMER = 60;
            break;
        case AL_MC_STAT_OK:
            MC.num_files = mc_list_files((struct DIRENTRY *)mc->entries);
            for (i = 0; i < mc->num_files; i++) {
                printf("     %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                if (strcmp(mc->filename, mc->entries[i].name) == 0) {
                    printf("  file found.\n");
                    mc->blocks = (mc->entries[i].size + 8191) / 8192;
                    AL_STEP = AL_STAGE_LOAD_FILE;
                    AL_RESULT = 2;
                    AL_TIMER = 2;
                    ret = 2;
                    goto done;
                }
            }
            printf("AUTO LOAD : file not found.\n");
            return 4;
        default:
            return ret;
        }
        break;
    case AL_STAGE_LOAD_FILE:
        auto_load_poll_card();
        if (MC.status != AL_MC_STAT_OK) {
            error = "AUTO LOAD : not OK slot 1(after ok).\n";
        } else {
            mc_clear_save_buffer();
            printf("AUTO LOAD : loading game.\n");
            if (mc_read_blocks(MC.port, MC.filename, mc->buf, MC.blocks) == 0) {
                error = "AUTO LOAD : game load error.\n";
            } else {
                printf("AUTO LOAD : checking data.\n");
                if (game_data_unpack((int)(mc->buf + 512)) == 0) {
                    error = "AUTO LOAD : game data error.\n";
                } else {
                    printf("AUTO LOAD : ok.\n");
                    ret = 3;
                    apply_volume();
                    AL_STEP = AL_STAGE_FINISH;
                    AL_RESULT = 3;
                    AL_TIMER = 60;
                    break;
                }
            }
        }
        printf(error);
        ret = 5;
        AL_STEP = AL_STAGE_FINISH;
        AL_RESULT = ret;
        AL_TIMER = 60;
        break;
    default:
        ret = 4;
        break;
    }
done:
    return ret;
}
#endif
