#ifndef DISPLAY_LOOP_H
#define DISPLAY_LOOP_H

/* A frame loop's routines, each skipped when null. vblank runs every vertical
   blank; the rest run once a frame in field order around draw and the flip. */
typedef struct {
    void (*vblank)(void);
    void (*frame_start)(void);
    void (*update)(void);
    int (*is_done)(void);       /* nonzero ends the loop and is its result */
    void (*draw)(int);
    void (*draw_end)(void);     /* after DrawSync, before the vsync wait */
    void (*idle)(void);         /* polled while wait_vblank waits */
    void (*pre_flip)(void);
    void (*post_flip)(void);
    unsigned char reset_gpu;    /* nonzero: ResetGraph(1) each frame, no DrawSync */
    unsigned char wait_vblank;  /* nonzero: wait one more vertical blank */
    unsigned char no_ot;        /* nonzero: no ordering table begun or drawn */
} LoopHooks;

extern LoopHooks *g_gtmenu_loop_hooks_ptr;

int run_display_loop(LoopHooks *hooks);

#endif
