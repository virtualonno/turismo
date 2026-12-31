#include "cd/iso9660.h"
#include <strings.h>

extern unsigned char g_iso_sector_buf[];

unsigned char *iso_find_dir_entry(char *name, int is_dir, unsigned char *buf)
{
    char upper[128];
    int len = 0;
    int c;
    int flen;
    unsigned char *p;
    unsigned char *end;
    while ((c = name[len]) != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        upper[len] = c;
        len++;
    }
    if (is_dir != 0) {
        upper[len] = 0;
        flen = len;
    } else {
        upper[len] = ';';
        upper[len + 1] = '1';
        upper[len + 2] = 0;
        flen = len + 2;
    }
    if (buf == 0) {
        buf = g_iso_sector_buf;
    }
    p = buf;
    end = p + 2048;
    while (1) {
        int rec_len = ((DirRec *)p)->len;
        unsigned char *next = p + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (((DirRec *)p)->name_len == flen && strncmp(upper, ((DirRec *)p)->name, flen) == 0) {
            return p;
        }
        p = next;
    }
    return 0;
}
