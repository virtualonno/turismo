/* Starts the credits roll at its top, with no fade and the hold after the last
   line set to its full length. */
#include "credits.h"
#include "gtend_internal.h"


void credits_reset(void)
{
    credits_scroll = 0;
    credits_phase = CREDITS_SCROLL;
    credits_first = 0;
    credits_fade = 0;
#if defined(VERSION_EU)
    credits_hold = 75;
#elif defined(VERSION_US)
    credits_hold = 90;
#else
    credits_hold = 150;
#endif
}
