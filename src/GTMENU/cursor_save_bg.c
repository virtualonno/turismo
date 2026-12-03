#include "gtmenu_internal.h"

typedef struct {
    unsigned char ot_addr[3];
    unsigned char len;
    unsigned int code;
    short x;
    short y;
    unsigned short uv;
    unsigned short clut;
    short w;
    short h;
} CursorBackupSprtPrim;



void cursor_save_bg(void *ot, int x, int y, int field)
{
    if (field < 0) {
        CursorBackupSprtPrim *p = (CursorBackupSprtPrim *)g_gtmenu_pkt_ptr;
        register CursorBackupSprtPrim *q __asm__("$4");
        unsigned int prev_prim, sh;
        g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_prim) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_prim), "r"(p) : "memory");
        q = p;
        p->len = 4;
        q->code = 0x80000000U;
        q->x = x;
        q->y = y;
        q->uv = g_gtmenu_cursor_backup_tex.uv[0];
        q->clut = g_gtmenu_cursor_backup_tex.clut[0];
        q->w = 32;
        q->h = 32;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            CursorBackupSprtPrim *p = (CursorBackupSprtPrim *)g_gtmenu_pkt_ptr;
            register CursorBackupSprtPrim *q __asm__("$4");
            unsigned int prev_prim, sh;
            g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_prim) : "r"(ot));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_prim), "r"(p) : "memory");
            q = p;
            p->len = 4;
            q->code = 0x80000000U;
            q->x = x;
            q->y = (y & -2) + i + field;
            q->uv = g_gtmenu_cursor_backup_tex.uv[field];
            q->clut = g_gtmenu_cursor_backup_tex.clut[field] + i + field;
            q->w = 32;
            q->h = 1;
        }
    }
}

typedef struct {
    unsigned char link[3];
    unsigned char len;
    unsigned int code;
    unsigned short src_x, src_y;
    short dst_x, dst_y;
    short w, h;
} MovePrim;


extern unsigned short g_gtmenu_cursor_backup_y[2];

void cursor_restore_bg(unsigned int *ot, int x, int y, int field)
{
    if (field < 0) {
        MovePrim *p = (MovePrim *)g_gtmenu_pkt_ptr;
        register MovePrim *q __asm__("$4");
        unsigned short src_y;
        unsigned int ot_next, sh;

        g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        q = p;
        p->len = 4;
        q->code = 0x80000000U;
        q->src_x = g_gtmenu_cursor_backup_tex.uv[0];
        src_y = g_gtmenu_cursor_backup_tex.clut[0];
        q->dst_x = x;
        q->dst_y = y;
        q->w = 32;
        q->h = 32;
        q->src_y = src_y;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            MovePrim *p = (MovePrim *)g_gtmenu_pkt_ptr;
            register MovePrim *q __asm__("$4");
            unsigned short src_y;
            unsigned int ot_next, sh;

            g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
            q = p;
            p->len = 4;
            q->code = 0x80000000U;
            q->src_x = g_gtmenu_cursor_backup_tex.uv[field];
            src_y = g_gtmenu_cursor_backup_y[field];
            q->dst_x = x;
            q->dst_y = (y & -2) + i + field;
            q->w = 32;
            q->h = 1;
            q->src_y = src_y + i + field;
        }
    }
}
