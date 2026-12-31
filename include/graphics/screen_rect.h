#ifndef SCREEN_RECT_H
#define SCREEN_RECT_H

/* 4-byte-aligned screen rectangle (inclusive/exclusive pixel coordinates). */
typedef struct ScreenRect {
    short x0;
    short y0;
    short x1;
    short y1;
} __attribute__((aligned(4))) ScreenRect;

/* Shared four-edge box used by menu and screen drawing. */
typedef struct MenuBounds {
    short left;
    short top;
    short right;
    short bottom;
} __attribute__((aligned(4))) MenuBounds;

/* 2D signed screen coordinate offset pair. */
typedef struct ScreenOffset {
    short x;
    short y;
} ScreenOffset;

/* Four-edge screen rectangle (left, top, right, bottom). */
typedef struct MenuBounds RectEdges;

/* Word-aliased 4-short screen rectangle for callers passing int[2] words. */
typedef union PackedScreenRect {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} PackedScreenRect;

/* Word-aliased 2-short screen coordinate pair and corner-pair box. */
typedef union PackedScreenPoint {
    struct {
        short x;
        short y;
    } s;
    int word;
} PackedScreenPoint;

typedef struct PackedScreenBox {
    PackedScreenPoint p0;
    PackedScreenPoint p1;
} PackedScreenBox;

static __inline__ ScreenRect screen_rect_make(short x0, short y0, short x1, short y1)
{
    ScreenRect r;
    r.x0 = x0;
    r.y0 = y0;
    r.x1 = x1;
    r.y1 = y1;
    return r;
}

static __inline__ ScreenRect screen_rect_init(short x0, short y0, short x1, short y1)
{
    ScreenRect r = { x0, y0, x1, y1 };
    return r;
}

static __inline__ PackedScreenRect packed_screen_rect_make(short x0, short y0, short x1, short y1)
{
    PackedScreenRect r;
    r.s.x0 = x0;
    r.s.y0 = y0;
    r.s.x1 = x1;
    r.s.y1 = y1;
    return r;
}

static __inline__ void screen_rect_set(ScreenRect *dst, short x0, short y0, short x1, short y1)
{
    ScreenRect rect;
    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = y1;
    *dst = rect;
}

#endif
