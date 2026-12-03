#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "tim_block.h"
#include "gtmain_internal.h"

struct TimUploadTpageInfo {
    char pad[0x12];
    unsigned short tx : 4;
    unsigned short ty : 1;
    unsigned short abr : 2;
    unsigned short tp : 2;
    unsigned short tpage_reserved : 7;
    unsigned short u;
    unsigned short v;
};

char *tim_upload_pixels(struct TimUploadTpageInfo *info, char *tim_data, int *tim_hdr)
{
    int tp;
    TimBlock *img = (TimBlock *)tim_data;
    unsigned short rect[4];
    switch (tim_hdr[1] & 7) {
    case 0: tp = 0; break;
    case 1: tp = 1; break;
    case 2: tp = 2; break;
    default: tp = 0; break;
    }
    rect[0] = img->x;
    rect[1] = img->y;
    rect[2] = img->w;
    rect[3] = img->h;
    LoadImage(rect, tim_data + 12);
    DrawSync(0);
    info->tx = img->x >> 6;
    info->ty = img->y >> 8;
    info->tp = tp;
    info->u = (img->x & 0x3f) << (2 - tp);
    info->v = img->y;
    return tim_data + img->bnum;
}
