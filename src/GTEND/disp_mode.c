#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtend_internal.h"
#include "ot_layer.h"

extern DispState g_gtend_disp;

void disp_set_vsync_mode(int mode)
{
    g_gtend_disp.vsync = mode;
}

/* Draw list: insert a layer by priority and share out the tables again;
   0 when its entries would not fit. */

extern OtPool g_gtend_ot_pool_state;

int ot_layer_add(OtLayer *layer)
{
    int added;
    OtLayer *prev;
    OtLayer *next;
    /* pointer walk keeps used and limit addressed off one base register */
    unsigned int *p = &g_gtend_ot_pool_state.used;
    unsigned int total = *p + layer->ot_len;

    p++;
    if (*p < total) {
        added = 0;
    } else {
        unsigned int *used;

        prev = 0;
        used = &g_gtend_ot_pool_state.used;
        *used += layer->ot_len;
        used -= 3;
        for (next = *(OtLayer **)used; next != 0; next = next->next) {
            if (layer->priority < next->priority) {
                break;
            }
            prev = next;
        }
        if (prev == 0) {
            g_gtend_ot_pool_state.head = layer;
        } else {
            prev->next = layer;
        }
        if (next != 0) {
            next->prev = layer;
        }
        layer->prev = prev;
        layer->next = next;
        ot_pool_assign_buffers();
        added = 1;
    }
    return added;
}

/* Display: shows or masks the display and records the requested state. */


void disp_set_mask(int on)
{
    g_gtend_disp.disp_mask = on;
    SetDispMask(on != 0);
}

void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *ds = &g_gtend_disp;
    int i;

    for (i = 0; i < 2; i++) {
        ds->draw[i].isbg = isbg;
        ds->draw[i].r0 = r;
        ds->draw[i].g0 = g;
        ds->draw[i].b0 = b;
    }
}
