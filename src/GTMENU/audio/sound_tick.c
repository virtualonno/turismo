/* Sound's per-frame callback: steps the voices, then the sequencer. */
#include "../gtmenu_internal.h"

void gtmenu_sound_vsync(void)
{
    sound_update();
    seq_update();
}
