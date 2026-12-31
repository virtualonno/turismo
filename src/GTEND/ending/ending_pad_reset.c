#include "../gtend_internal.h"
#include "system/heap.h"
#include "audio/inst_bank.h"
#include "../inst_bank_load.h"
#include "input/player_pad.h"
#include "../sound_entry.h"
#include "input/input_decls.h"
/* Clears the ending's pad record and sets each button's key repeat from the defaults. */

union GtendInstBankStorage {
    struct InstBank header;
    unsigned char raw[0x800];
};

static PadState ending_pad;
static union GtendInstBankStorage inst_bank;


void ending_pad_reset(void)
{
    player_pad_reset(&ending_pad);
}

/* Reads pad port 0 into the ending's pad record and returns the record. */


int ending_pad_read(void)
{
    unsigned char *raw;
    int pad;

    raw = pad_get_raw_packet(0);
    pad = (int)&ending_pad;
    player_pad_decode((PadState *)pad, (PadPacket *)raw);
    return pad;
}

/* Loads the program's instrument bank to SPU RAM 0x40000, staged through the
   largest free heap block. */

void ending_load_inst_bank(void)
{
    unsigned int size;
    void *buf;

    size = heap_max_free_block();
    buf = heap_alloc(size);
    gtend_load_inst_bank(&inst_bank.header, 0x40000, buf, 0x800, 0);
    heap_free(buf);
}

/* Plays entry idx of a table of 20-byte sound entries; no routine calls it. */

static void ending_play_sound_entry(int idx)
{
    sound_entry_play_stereo((SoundEntry *)&inst_bank.header.samples[idx], 0);
}
