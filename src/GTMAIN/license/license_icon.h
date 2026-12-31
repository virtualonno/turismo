#ifndef GTMAIN_LICENSE_ICON_H
#define GTMAIN_LICENSE_ICON_H

/* 16-byte license tier icon sprite descriptor. */
typedef struct SessionTierIcon {
    unsigned short tpage;
    unsigned char pad_02[2];
    unsigned char u, v;
    unsigned short clut;
    unsigned short w, h;
    unsigned short draw_w, draw_h;
} Icon;

extern Icon k_gtmain_license_tier_icons[];

#endif
