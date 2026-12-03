#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"
extern struct GTScreenDescriptor speed_test_results_screen;

int show_speed_test_time_result(int time, int rank, int records)
{
    race_menu_set_initial_screen((int)&speed_test_results_screen);
    return arc_result_menu(0, rank, records, 0, 0, 1, time, 4, 0x16, 0);
}
