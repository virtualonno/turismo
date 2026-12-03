#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "tex_table.h"
#include "tim_block.h"
#include "gtmain_internal.h"

void tex_table_init(int slot_table)
{
    g_gtmain_tex_slot_array_ptr = slot_table;
    g_gtmain_tex_slot_count = 0;
}

int tex_table_byte_size(int resource)
{
    int count;

    count = *(int *)resource;
    return ((count << 1) + count) << 3;
}

extern char *g_gtmain_tex_slot_array_ptr;

int tex_slot_clut_ptr(int slot_index)
{
    return (((slot_index << 1) + slot_index) << 3) + (int)g_gtmain_tex_slot_array_ptr + 0x10;
}

int tex_slot_tpage_ptr(int slot_idx)
{
    return (((slot_idx << 1) + slot_idx) << 3) + (int)g_gtmain_tex_slot_array_ptr + 0x12;
}

/* The u coordinate of a loaded texture's image. */

int tex_slot_u(int slot)
{
    return ((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[slot].u;
}

/* The v coordinate of a loaded texture's image. */

int tex_slot_v(int slot)
{
    return ((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[slot].v;
}

int tex_table_find(char *name)
{
    int i;
    for (i = 0; i < g_gtmain_tex_slot_count; i++) {
        if (strcmp(g_gtmain_tex_slot_array_ptr + i * 24, name) == 0) {
            return i;
        }
    }
    return -1;
}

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

enum {
    TIM_BPP_4 = 0,
    TIM_BPP_8 = 1,
    TIM_BPP_16 = 2
};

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
    case TIM_BPP_4: tp = 0; break;
    case TIM_BPP_8: tp = 1; break;
    case TIM_BPP_16: tp = 2; break;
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
