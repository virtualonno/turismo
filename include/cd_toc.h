#ifndef CD_TOC_H
#define CD_TOC_H

/* CD table-of-contents track entry (first/last or minute/second BCD pair). */
struct Toc {
    unsigned char first;
    unsigned char last;
};

#endif
