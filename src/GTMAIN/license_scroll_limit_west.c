#include "gtmain_internal.h"

int license_description_scroll_limit_west(int desc_id)
{
    int limit;

    limit = draw_description_text(desc_id, 0, 0, 0) - 0xb;
    if (limit < 0) {
        limit = 0;
    }
    return limit;
}
