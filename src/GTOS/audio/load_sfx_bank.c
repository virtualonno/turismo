#include "audio/inst_bank.h"
#include "../gtos_internal.h"
#include "audio/audio_decls.h"

static union {
    struct InstBank header;
    unsigned char raw[0x800];
} sfx_bank;

/* Loads an archive's instrument bank as the sound-effect bank at SPU 0x1010. */

void load_sfx_bank(int index)
{
    gtos_inst_bank_load(&sfx_bank.header, 0x1010, g_gtos_mdec_still_rl_buf, 0x800, index);
}
/* Loads instrument bank 2 of an archive, the music sequences' bank, at SPU 0x2C800. */

void load_seq_bank(struct InstBank *bank, char *buf, int size)
{
    gtos_inst_bank_load(bank, 0x2c800, buf, size, 2);
}

void play_sfx_centred(int index)
{
    sound_play_stereo(index * sizeof(struct Sample) + (int)sfx_bank.header.samples, 0);
}
/* Plays a sound-effect bank sample at a volume, pan and priority. */

void play_sfx_sample(int index, int vol, int pan, int prio)
{
    /* byte-offset arithmetic preserves exact stride calculation into samples */
    sound_play_sample((struct Sample *)(index * sizeof(struct Sample) + (char *)sfx_bank.header.samples), vol, pan, prio);
}
