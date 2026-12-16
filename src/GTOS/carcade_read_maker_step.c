#include "carcade.h"
#include "carcade_read_maker_step.h"

extern signed char g_gtos_carcade_load_slot;
extern signed char g_gtos_carcade_load_part;
extern signed char k_gtos_carcade_maker_base_entries[12];
extern int g_gtos_carcade_stream_busy;
extern struct CarcadeSlot g_gtos_carcade_slots[][4];

int carcade_read_maker_step(int maker, int player)
{
    signed char *st = &g_gtos_carcade_read_state;
    int r = 0;

    switch (*st) {
    case CARCADE_IDLE:
        *st = CARCADE_START;
        /* fallthrough */
    case CARCADE_START:
    case CARCADE_READING:
        switch (g_gtos_carcade_load_part) {
        case 0:
            carcade_read_entry(g_gtos_carcade_load_slot * 2 + k_gtos_carcade_maker_base_entries[maker], g_gtos_carcade_slots[player][g_gtos_carcade_load_slot].texture_addr);
            break;
        case 1:
        {
            int idx = g_gtos_carcade_load_slot;
            int p = idx * 2;
            int t = k_gtos_carcade_maker_base_entries[maker] + 1;
            carcade_read_entry(p + t, g_gtos_carcade_slots[player][idx].model_addr);
            break;
        }
        }
        break;
    case CARCADE_DONE:
    {
        signed char *sub = &g_gtos_carcade_load_part;
        *st = CARCADE_IDLE;
        switch (*sub) {
        case 0:
            *sub = 1;
            break;
        case 1:
        {
            signed char *idx = &g_gtos_carcade_load_slot;
            g_gtos_carcade_slots[player][*idx].ready = 1;
            *sub = 0;
            (*idx)++;
            break;
        }
        }
        if (g_gtos_carcade_load_slot >= 4) {
            r = 1;
            *(signed char *)&g_gtos_carcade_stream_busy = 0;
        }
        break;
    }
    }
    return r;
}

void cd_read_stop(void);

void carcade_abort_read(void)
{
    cd_read_stop();
    *(signed char *)&g_gtos_carcade_stream_busy = 0;
}
