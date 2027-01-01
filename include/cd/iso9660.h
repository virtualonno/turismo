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

/* Byte offsets of the little-endian LBA field inside DirRec and IsoVolumeDescriptor. */
#define ISO_DIRREC_LBA_LO       2
#define ISO_DIRREC_LBA_HI       5
#define ISO_PVD_ROOT_LBA_LO     158
#define ISO_PVD_ROOT_LBA_HI     161

#if GT_LOCALE_WEST
#define CD_QUERY_CAPTURE_CALLER(caller_ra) PSX_GET_RETURN_ADDRESS(caller_ra)
#define CD_QUERY_LOG_NOT_FOUND(query_path, caller_ra) \
    printf("CDFileQuery: %s not found, call from %08X\n", (query_path), (caller_ra))
#else
#define CD_QUERY_CAPTURE_CALLER(caller_ra) ((void)(caller_ra))
#define CD_QUERY_LOG_NOT_FOUND(query_path, caller_ra) ((void)(query_path), (void)(caller_ra))
#endif

#endif
