#include "gt_crt.h"
#include "../gtmain_internal.h"

char *get_car_file(void)
{
    return (char *)crt_getenv((int)"car.file");
}
