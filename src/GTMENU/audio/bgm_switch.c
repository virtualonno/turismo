/* Switches the menu music: stops it, selects another sequence, starts it again. */
#include "../gtmenu_internal.h"

void bgm_switch(int idx)
{
    bgm_stop();
    bgm_change(idx);
    bgm_start();
}
