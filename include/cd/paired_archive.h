#ifndef PAIRED_ARCHIVE_H
#define PAIRED_ARCHIVE_H

#include "cd/archive.h"

/* The course and sky archives store two members per index. The temporary
 * directory passed to the reader lists the selected pair in reverse order. */
typedef struct {
    int words[4];
} ArchivePrefix;

typedef struct {
    ArchiveEntry first;
    ArchiveEntry second;
} ArchivePair;

typedef struct {
    ArchivePrefix header;
    ArchivePair entries[1];
} PairedArchive;

typedef struct {
    ArchivePrefix header;
    ArchiveEntry second;
    ArchiveEntry first;
} ArchivePairLoad;

static inline void archive_select_pair(ArchivePairLoad *desc, const PairedArchive *table, int index)
{
    desc->header = table->header;
    desc->second = *(const ArchiveEntry *)((unsigned long)table
        + (((index << 2) + (index << 1)) << 2)
        + sizeof(ArchivePrefix) + sizeof(ArchiveEntry));
    desc->first = *(const ArchiveEntry *)((((index << 1) + index) << 3)
        + (unsigned long)table + sizeof(ArchivePrefix));
}

#endif
