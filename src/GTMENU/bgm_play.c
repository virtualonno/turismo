#include "gtmenu_internal.h"
#include "sequence.h"
/* Restart the BGM sequence and fade it in to the BGM volume. */


void bgm_start(void)
{
    int seq;

    seq = (int)bgm_seq;
    gtmenu_seq_start_gtmenu(seq);
    gtmenu_seq_fade_volume_gtmenu(seq, *(unsigned short *)&bgm_volume, 0x64);
}

/* Fade the BGM sequence out and stop it. */


void bgm_stop(void)
{
    int seq;

    seq = (int)bgm_seq;
    gtmenu_seq_fade_volume_gtmenu(seq, 0, 0x3e8);
    seq_stop((struct GtosSequence *)seq);
}

/* Restart the BGM sequence, fading it in to the BGM volume over ms milliseconds. */


void bgm_start_fade(int ms)
{
    int seq;

    seq = (int)bgm_seq;
    gtmenu_seq_start_gtmenu(seq);
    gtmenu_seq_fade_volume_gtmenu(seq, *(unsigned short *)&bgm_volume, ms);
}

/* The BGM volume, 0 to 0x3fff. */

int bgm_get_volume(void)
{
    return *(unsigned short *)&bgm_volume;
}
