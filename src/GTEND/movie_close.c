/* Detaches the movie's CD and MDEC callbacks and waits for the CD to go idle. */
#include "gtend_internal.h"

void movie_close(void)
{
    movie_detach_callbacks();
    do {
    } while (xa_poll_state(0) != 0);
}
