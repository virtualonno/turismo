#include "inst_bank.h"
#include "gtos_internal.h"
/* Plays a sound-effect bank sample at full volume, panned to the centre. */

extern struct InstBank g_gtos_sfx_inst_bank;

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
