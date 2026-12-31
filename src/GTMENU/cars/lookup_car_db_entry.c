/* Car database: find a car by its code; a code whose fifth letter is 'r' falls back to the 'n' car. */
#include "gt_crt.h"
#include "../gtmenu_internal.h"

int lookup_car_db_entry(int name, int data, int group)
{
    int found;
    int index;
    struct { int prefix; char variant; } code;
    char kind;

    crt_strcpy((int)&code, name);
    found = find_car_db_entry((int)&code, data, group, 0);
    index = found;
    if (found < 0) {
        kind = code.variant;
        if (kind == 'r') {
            code.variant = 'n';
            index = find_car_db_entry((int)&code, data, group, 1);
        } else {
            index = found;
        }
    }
    return index;
}
