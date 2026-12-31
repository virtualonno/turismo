#ifndef GT_CONFIG_H
#define GT_CONFIG_H

/* Orthogonal 0/1 capability predicates derived from target defines. */

/* Video standard */
#if defined(REGION_PAL) || defined(VERSION_EU)
#define GT_VIDEO_PAL  1
#define GT_VIDEO_NTSC 0
#else
#define GT_VIDEO_PAL  0
#define GT_VIDEO_NTSC 1
#endif

/* Territory / localization */
#if defined(VERSION_EU)
#define GT_LOCALE_JP   0
#define GT_LOCALE_US   0
#define GT_LOCALE_EU   1
#define GT_LOCALE_WEST 1
#elif defined(VERSION_US)
#define GT_LOCALE_JP   0
#define GT_LOCALE_US   1
#define GT_LOCALE_EU   0
#define GT_LOCALE_WEST 1
#else
#define GT_LOCALE_JP   1
#define GT_LOCALE_US   0
#define GT_LOCALE_EU   0
#define GT_LOCALE_WEST 0
#endif

/* Program role */
#if defined(PROGRAM_GTOS)
#define GT_PROG_GTOS 1
#else
#define GT_PROG_GTOS 0
#endif

#if defined(PROGRAM_GTEND)
#define GT_PROG_GTEND 1
#else
#define GT_PROG_GTEND 0
#endif

/* CRT storage ownership per program */
#define GT_CRT_OWNS_BUF_SIZE     (GT_PROG_GTOS || GT_PROG_GTEND)
#define GT_CRT_OWNS_HEAP_RESERVE (!GT_PROG_GTEND)

#define GT_PART_TAIL_COUNT (GT_LOCALE_WEST ? 2 : 3)

#endif /* GT_CONFIG_H */
