#include "gtos_internal.h"
#include <sys/types.h>
#include "carcade.h"

extern int g_gtos_carcade_stream_state_eu;
extern int g_gtos_carcade_stream_slot_eu;
extern int g_gtos_carcade_stream_substep_eu;

int carcade_begin_read(void)
{
    int busy;

    busy = *(char *)&g_gtos_carcade_stream_busy;
    if (!(busy != 1)) {
        return 0;
    }
    *(char *)&g_gtos_carcade_stream_slot_eu = 0;
    *(char *)&g_gtos_carcade_stream_substep_eu = 0;
    *(char *)&g_gtos_carcade_stream_state_eu = 0;
    *(char *)&g_gtos_carcade_stream_busy = 1;
    return 1;
}

extern signed char k_gtos_carcade_maker_base_entries[];
extern char g_gtos_car_preview_selected[];
extern signed char g_gtos_car_preview_stage[];
extern struct CarcadeSlot g_gtos_carcade_slots[][4];
extern int g_gtos_carcade_p2_stage_buf;
extern int g_gtos_carcade_p1_stage_buf;

void carcade_prepare_maker_slots(int selection, int bank)
{
    int first = k_gtos_carcade_maker_base_entries[selection];
    int i = 0;
    int buffer;
    int index;
    int offset;
    CarcadeIndex **archiveBase;
    char *slotBase;
    int mask;
    CarcadeIndex *archive;

    if (bank == 0) {
        buffer = g_gtos_carcade_p1_stage_buf;
    } else {
        buffer = g_gtos_carcade_p2_stage_buf;
    }
    slotBase = (char *)g_gtos_carcade_slots;
    archiveBase = &g_gtos_carcade_index;
    mask = ~3;
    index = first;
    offset = bank * sizeof(g_gtos_carcade_slots[0]);
    do {
        struct CarcadeSlot *slot = (struct CarcadeSlot *)(offset + (int)slotBase);
        slot->f0 = buffer;
        archive = *archiveBase;
        slot->f4 = archive->entries[index].f8;
        buffer += archive->entries[index].size;
        buffer = (buffer + 3) & mask;
        slot->f8 = buffer;
        slot->f12 = archive->entries[index + 1].f8;
        buffer += archive->entries[index + 1].size;
        buffer = (buffer + 3) & mask;
        index += 2;
        slot->f16 = 0;
        offset += sizeof(*slot);
    } while (++i < 4);
    g_gtos_car_preview_selected[bank] = 0;
    g_gtos_car_preview_stage[bank] = 0;
}
