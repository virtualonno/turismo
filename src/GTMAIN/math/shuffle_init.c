/* Shuffle bag: a fresh random order of count entries, drawn from the start. */
#include "../gtmain_internal.h"

void shuffle_init(char *bag, int count)
{
    bag[0] = 0;
    bag[1] = count;
    fill_random_order((unsigned char *)bag + 2, count);
}
