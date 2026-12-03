#ifndef IMAGE_ENTRY_H
#define IMAGE_ENTRY_H

struct ImageEntry {
    unsigned short location;
    unsigned char reserved[6];
    unsigned char data[68];
};

#endif
