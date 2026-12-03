#ifndef GTMENU_MENU_BROWSER_CONFIG_H
#define GTMENU_MENU_BROWSER_CONFIG_H

typedef struct {
    int f0;
    short f4;
    short f6;
    int f8;
    int fC;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f1A;
    short f1C;
    short f1E;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
    short f2A;
    short f2C;
    short f2E;
    short f30;
    short f32;
    short f34;
    short f36;
    short f38;
    short f3A;
    short f3C;
    short f3E;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4A;
    short f4C;
    short f4E;
    short f50;
    short f52;
    unsigned char before_vram_rect_padding[20];
    short f68;
    short f6A;
    short f6C;
    short f6E;
    unsigned char between_vram_rects_padding[12];
    short f7C;
    short f7E;
    short f80;
    short f82;
    unsigned char before_region_padding[8];
    short f8C;
    short f8E;
    short f90;
    short f92;
    char strs[16][24];
} MenuBrowserConfig;

extern MenuBrowserConfig g_gtmenu_browser_config;

#endif
