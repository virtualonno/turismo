#ifndef GTMENU_PAGE_SCREEN_H
#define GTMENU_PAGE_SCREEN_H

/* Page image fields in the menu configuration; other fields are omitted. */
typedef struct {
    unsigned short w;
    unsigned short h;
    unsigned char pad_2[2];
    unsigned short top;
    unsigned char pad_0[0x58];
    unsigned short img_x;
    unsigned short img_y;
    unsigned short clut_x;
    unsigned short clut_y;
    unsigned char pad_1[0x4C];
    char bg_anchor_name[1];
} PageScreenConfig;

extern PageScreenConfig g_gtmenu_page_screen_cfg;

#endif
