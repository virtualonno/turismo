#include "inst_bank.h"
#include "gtos_internal.h"
/* Loads an archive's instrument bank as the sound-effect bank at SPU 0x1010. */

/* Loads an archive's instrument bank as the sound-effect bank at SPU 0x1010. */

extern struct InstBank g_gtos_sfx_inst_bank;

void load_sfx_bank(int index)
{
    gtos_inst_bank_load(&g_gtos_sfx_inst_bank, 0x1010, g_gtos_mdec_still_rl_buf, 0x800, index);
}
/* Loads instrument bank 2 of an archive, the music sequences' bank, at SPU 0x2C800. */

void load_seq_bank(struct InstBank *bank, char *buf, int size)
{
    gtos_inst_bank_load(bank, 0x2c800, buf, size, 2);
}

void play_sfx_centred(int index)
{
    sound_play_stereo(index * sizeof(struct Sample) + (int)g_gtos_sfx_inst_bank.samples, 0);
}
/* Plays a sound-effect bank sample at a volume, pan and priority. */

void play_sfx_sample(int index, int vol, int pan, int prio)
{
    /* byte-offset arithmetic preserves exact stride calculation into samples */
    sound_play_sample((struct Sample *)(index * sizeof(struct Sample) + (int)g_gtos_sfx_inst_bank.samples), vol, pan, prio);
}
