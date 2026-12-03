#include "gtmain_internal.h"

void model_set_relocate(char *base, unsigned int clut);
void relocate_prize_model_set(char *base, unsigned int clut)
{
    model_set_relocate(base, clut);
}
