#include "gtmenu_internal.h"

void cursor_save_bg(void *ot, int x, int y, int field)
{
    register DrMovePrim *q __asm__("$4");

    if (field < 0) {
        DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
        unsigned int prev_prim, sh;
        g_gpu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_prim) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_prim), "r"(p) : "memory");
        q = p;
        p->len = 4;
        q->code = 0x80000000U;
        q->x0 = x;
        q->y0 = y;
        q->x1 = g_gtmenu_cursor_backup_tex.uv[0];
        q->y1 = g_gtmenu_cursor_backup_tex.clut[0];
        q->w = 32;
        q->h = 32;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
            unsigned int prev_prim, sh;
            g_gpu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_prim) : "r"(ot));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_prim), "r"(p) : "memory");
            q = p;
            p->len = 4;
            q->code = 0x80000000U;
            q->x0 = x;
            q->y0 = (y & -2) + i + field;
            q->x1 = g_gtmenu_cursor_backup_tex.uv[field];
            q->y1 = g_gtmenu_cursor_backup_tex.clut[field] + i + field;
            q->w = 32;
            q->h = 1;
        }
    }
}

extern unsigned short g_gtmenu_cursor_backup_y[2];

void cursor_restore_bg(unsigned int *ot, int x, int y, int field)
{
    register DrMovePrim *q __asm__("$4");

    if (field < 0) {
        DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
        unsigned short src_y;
        unsigned int ot_next, sh;

        g_gpu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        q = p;
        p->len = 4;
        q->code = 0x80000000U;
        q->x0 = g_gtmenu_cursor_backup_tex.uv[0];
        src_y = g_gtmenu_cursor_backup_tex.clut[0];
        q->x1 = x;
        q->y1 = y;
        q->w = 32;
        q->h = 32;
        q->y0 = src_y;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
            unsigned short src_y;
            unsigned int ot_next, sh;

            g_gpu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
            q = p;
            p->len = 4;
            q->code = 0x80000000U;
            q->x0 = g_gtmenu_cursor_backup_tex.uv[field];
            src_y = g_gtmenu_cursor_backup_y[field];
            q->x1 = x;
            q->y1 = (y & -2) + i + field;
            q->w = 32;
            q->h = 1;
            q->y0 = src_y + i + field;
        }
    }
}
