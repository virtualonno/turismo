#include "credits.h"
#include "gtend_internal.h"
#include "player_pad.h"


/* The ending's per-frame update: feeds the movie, reads the pad; START skips to the fade-out. */
void ending_update(void)
{
    ending_movie_update();
    pad_update();
    if ((((PadState *)ending_pad_read())->trig & 8) != 0) {
        credits_phase = CREDITS_FADE;
    }
}

/* The frame loop's finished test for the ending. */

int ending_is_done(void)
{
    return g_gtend_ending_done;
}
