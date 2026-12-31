#include "../gtmain_internal.h"

int main(int argc, char **argv)
{
    gtmain_run_main();
}

void gtmain_audio_tick(void)
{
    sound_update();
    seq_update();
}
