#ifdef VERSION_US
#include "heap.h"
#include "scroll_list.h"

void *crt_memset(void *, int, unsigned int);

struct ScrollListObject *alloc_scroll_list_us_gtmenu_us(void)
{
    struct ScrollListObject *list;

    list = heap_alloc(sizeof(*list));
    if (list != 0) {
        crt_memset(list, 0, sizeof(*list));
    }
    return list;
}
#endif

#ifdef VERSION_EU
#include "heap.h"
#include "scroll_list.h"

void *crt_memset(void *, int, unsigned int);

struct ScrollListObject *alloc_scroll_list_eu(void)
{
    struct ScrollListObject *list;

    list = heap_alloc(sizeof(*list));
    if (list != 0) {
        crt_memset(list, 0, sizeof(*list));
    }
    return list;
}
#endif
