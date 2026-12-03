#include "gtmenu_internal.h"

struct WeightStagePartEntry {
    unsigned char a;
    unsigned char b;
    char pad[18];
};
struct WeightStagePartTable {
    char pad[24];
    struct WeightStagePartEntry items[1];
};
int car_db_get_table(int idx);

int part_weight_stage(short idx)
{
    struct WeightStagePartEntry *items = ((struct WeightStagePartTable *)car_db_get_table(25))->items;

    if (idx < 0) {
        return 0;
    }
    return items[idx].b + 1;
}
