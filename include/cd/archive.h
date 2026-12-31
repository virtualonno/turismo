#ifndef ARCHIVE_H
#define ARCHIVE_H

/* An archive file's header: a 16-byte fixed part, then one 12-byte entry per
   member giving its byte offset in the file and its stored and unpacked sizes.
   No program reads the fixed part's first three words. Entries 0..168 fit
   wholly within the first 2048-byte CD sector; entry 169 starts at byte 2044
   and straddles the sector 0/1 boundary. */
typedef struct ArchiveEntry {
    unsigned int offset;
    unsigned int comp_size;
    unsigned int size;
} ArchiveEntry;

typedef struct ArchiveHeader {
    unsigned char pad_0[4];
    unsigned char pad_1[4];
    unsigned char pad_2[4];
    short flags;
    short count;
    ArchiveEntry entries[1];
} ArchiveHeader;

/* flags: the members are stored compressed */
#define ARCHIVE_COMPRESSED 0x8000

#endif
