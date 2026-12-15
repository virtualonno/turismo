#ifndef VIDEO_MODE_INFO_H
#define VIDEO_MODE_INFO_H

/* A row of the PS1 display mode preset table (first 5 columns read by set_mode). */
typedef struct {
    unsigned short flag;
    unsigned short w;
    unsigned short h;
    unsigned short x2;
    unsigned short y2;
    unsigned short vram_params[5];
} VideoModeInfo;

#endif /* VIDEO_MODE_INFO_H */
