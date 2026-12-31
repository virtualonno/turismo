#include "../gtmain_internal.h"
#include "gt_errno.h"
#include "gt_crt.h"

int path_is_separator(int ch)
{
    int c;
    int is_sep;

    c = ch << 0x18 >> 0x18;
    if (c == 0x2f || c == 0x5c) {
        is_sep = 1;
    } else {
        is_sep = 0;
    }
    return is_sep;
}

char *path_resolve(char *dst, const char *src)
{
    int len;
    int started;
    char *p;
    int c;

    p = dst;
    if (crt_getcwd_default(p) == 0) {
        errno = EIO;
        return 0;
    }
    len = crt_strlen(p);
    if (len != 1) {
        p[len++] = '/';
    }
    for (started = 0; (c = *src) != 0; started = 1) {
        if (path_is_separator(c)) {
            if (!started) {
                p[0] = '/';
                len = 1;
            }
            src++;
            continue;
        }
        if (c == '.') {
            c = src[1];
            if (c == 0) {
                src++;
                continue;
            } else if (path_is_separator(c)) {
                src += 2;
                continue;
            } else if (c == '.') {
                if (!path_is_separator(src[2])) {
                    break;
                }
                while (len >= 2) {
                    len--;
                    if (path_is_separator(p[len - 1])) {
                        break;
                    }
                }
                src += 3;
                continue;
            }
        }
        while ((c = *src) != 0) {
            if (len >= 124) {
                errno = ENAMETOOLONG;
                return 0;
            }
            src++;
            if (c == '\\') {
                c = '/';
            }
            p[len++] = c;
            if (c == '/') {
                break;
            }
        }
    }
    p[len] = 0;
    errno = 0;
    return dst;
}
