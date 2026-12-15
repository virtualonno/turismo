#ifndef GTMAIN_ACTIVE_CAMERA_PTR_H
#define GTMAIN_ACTIVE_CAMERA_PTR_H

struct GtmainActiveCameraPtr {
    unsigned char _unk_0x00[120];
    int x;
    int y;
    int z;
    unsigned char _unk_0x84[2];
    unsigned short angle;
    unsigned char _unk_0x88[24];
    int matrix[8];
};

#endif
