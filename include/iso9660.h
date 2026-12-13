#ifndef ISO9660_H
#define ISO9660_H

/* ISO 9660 directory record; multi-byte fields are little-endian, then big-endian. */
struct DirRec {
    unsigned char len;
    unsigned char ext_len;
    int lba;
    int lba_be;
    int size;
    int size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap_size;
    unsigned char vol_seq[4];
    unsigned char name_len;
    char name[16];
} __attribute__((packed));

typedef struct DirRec DirRec;

/* ISO 9660 primary volume descriptor, through the root record. */
typedef struct {
    unsigned char type;
    char identifier[5];
    unsigned char version;
    unsigned char before_root[149];
    DirRec root;
} IsoVolumeDescriptor;

#endif
