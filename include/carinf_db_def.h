#ifndef CARINF_DB_DEF_H
#define CARINF_DB_DEF_H

/* The car database file: a directory of 39 tables, each a header, its fixed-size entries and
   then its strings, which an entry names by key (group << 16 | string). */

#define CARINF_TABLE_COUNT 39
#define CARINF_COLOR_TABLE 38

typedef struct {
    int offset; /* from the start of the file */
    unsigned char pad_1[4];
    unsigned char pad_2[4];
} CarinfDirEntry;

typedef struct CarinfDb {
    unsigned char pad_3[16];
    CarinfDirEntry tables[CARINF_TABLE_COUNT];
} CarinfDb;

/* A table's header; its entries follow it. */
typedef struct CarInfTable {
    unsigned char pad_0[14];
    unsigned short count;
    int *strings; /* a group count, one pointer per group, then the groups: each a
                     count of length-prefixed strings */
    int entry_size;
} CarinfTable;

#endif /* CARINF_DB_DEF_H */
