#ifndef ORDERING_TABLE_H
#define ORDERING_TABLE_H

#include <sys/types.h>

/* The two ordering tables have matching slices in list order.
 * Lengths and capacities count ordering-table words. */
struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    u_long *ot[2];
    u_long *cur;
};

struct OtPool {
    struct OtNode *head;
    u_long *ot[2];
    unsigned int used;
    unsigned int limit;
};

extern struct OtPool g_ot_pool_state;
extern char *g_gpu_pkt_ptr;
extern char *g_gpu_pkt_end;
extern char *g_gpu_pkt_bases[2];
extern int g_gpu_pkt_buf_idx;
extern int g_gpu_pkt_pool_size;

unsigned int *add_tpage_prim(unsigned int *ot, unsigned short tpage);
unsigned int *draw_rect_outline(unsigned int *ot, const void *rect, unsigned int color);
unsigned int *draw_rect_poly(unsigned int *ot, const void *rect, unsigned int color);


unsigned int *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right);
unsigned int *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);
void disp_set_mask(int on);
void ot_init_buffers(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
void ot_pool_init(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
unsigned long *ot_pool_tail(int idx);

#endif
