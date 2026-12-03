#include "gt_crt.h"
#include "gtmain_internal.h"

int get_car_file(void)
{
    return crt_getenv((int)"car.file");
}
