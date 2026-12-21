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

extern void *g_gpu_pkt_ptr;
extern char *g_gpu_pkt_bases[2];
extern int g_gpu_pkt_pool_size;

void *add_tpage_prim(void *ot, unsigned short tpage);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);

#endif
