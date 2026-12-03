#include "gtmain_internal.h"

static int mc_handle_choice_transition(int choice, int cancel_state, int cancel_sfx, int opt0_state, int opt0_sfx, int opt1_state, int opt1_sfx)
{
    if (choice == -2) {
        menu_play_sfx_gtmain(cancel_sfx);
        mc_enter_state(cancel_state);
    } else if (choice != -1) {
        if (choice == 0) {
            menu_play_sfx_gtmain(opt0_sfx);
            if (opt0_state < 0) {
                return -1;
            }
            mc_enter_state(opt0_state);
        } else {
            menu_play_sfx_gtmain(opt1_sfx);
            if (opt1_state < 0) {
                return -1;
            }
            mc_enter_state(opt1_state);
        }
    }
    return 0;
}
asm("\t.globl\tmc_handle_prompt_answer\nmc_handle_prompt_answer = mc_handle_choice_transition\n");
