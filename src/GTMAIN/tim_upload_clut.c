#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "tim_block.h"
#include "gtmain_internal.h"

struct TimClutBits {
    unsigned short x : 6;
    unsigned short y : 9;
    unsigned short reserved_high_bit : 1;
};

struct TimClutOut {
    char pad[16];
    union {
        unsigned short value;
        struct TimClutBits bits;
    } clut;
};


char *tim_upload_clut(struct TimClutOut *out, char *data, int *header)
{
    int colors;
    TimBlock *img;
    unsigned short rect[4];

    if (!(header[1] & 8)) {
        out->clut.value = 0;
    } else {
        img = (TimBlock *)data;
        switch (header[1] & 7) {
        case 0: colors = 16; break;
        case 1: colors = 256; break;
        default: colors = 0; break;
        }
        if (colors != 0) {
            rect[0] = img->x;
            rect[1] = img->y;
            rect[2] = img->w;
            rect[3] = img->h;
            LoadImage(rect, data + 12);
            DrawSync(0);
        }
        data += img->bnum;
        out->clut.bits.x = img->x >> 4;
        out->clut.bits.y = img->y;
    }
    return data;
}
