#ifndef GTMAIN_FRAME_LOOP_H
#define GTMAIN_FRAME_LOOP_H

/* The callbacks run_frame_loop calls each frame, in field order, until is_done
   returns nonzero; any may be null.  vsync runs from the VSync interrupt. */
typedef struct GtmainFrameLoop {
    void (*vsync)();
    void (*begin)();
    void (*update)();
    int (*is_done)();
    void (*draw)();
    void (*after_sync)();       /* after the frame's drawing has finished */
    void (*idle)();             /* polled while wait_vblank waits */
    void (*before_flip)();
    void (*after_flip)();
    unsigned char reset_gpu;    /* ResetGraph(1) after the wait instead of DrawSync */
    unsigned char wait_vblank;  /* nonzero: wait one more vblank before the flip */
    unsigned char no_ot;        /* the loop neither opens nor draws an ordering table */
} GtmainFrameLoop;
typedef GtmainFrameLoop FrameLoop;

int run_frame_loop(FrameLoop *loop);

#endif
