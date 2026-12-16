#include "gtmain_internal.h"
#include "set_car_model_bank.h"

int g_gtmain_car_tex_file_id_base = 0;

void set_car_model_bank(int bank_select)
{
    if (bank_select != 0) {
        g_gtmain_car_tex_file_id_base = car_count();
    } else {
        g_gtmain_car_tex_file_id_base = 0;
    }
}
