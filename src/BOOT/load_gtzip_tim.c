/* Unpacks a GT-ZIP packed TIM and loads it into VRAM at the given CLUT and image positions. */
#include "gtzip.h"
#include "boot_internal.h"

extern char g_boot_gtzip_unpack_buf_data[];
void *gtzip_unpack(void *dst, GtZip *zip);

void load_gtzip_tim(int clut_xy, int image_xy, GtZip *zip)
{
    int *tim;

    tim = (int *)gtzip_unpack(g_boot_gtzip_unpack_buf_data, zip);
    load_tim(tim, clut_xy, -1, image_xy, -1, 1);
}

int s_boot_pad_active_pad_id;
int g_boot_cd_param;
unsigned char g_boot_cd_com;
