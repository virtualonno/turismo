/* Resolves a player's car to its index in the car list from the car's code
   in the car database; with the record's halfword at 34 set, the code's
   variant with 'r' fifth. */
#include "gt_crt.h"
#include "part_table.h"

extern unsigned short g_gtmain_player_car_records[][48];
extern short g_gtmain_player_car_ids[];
int find_car_index_by_code(int);

void resolve_car_model_id(int player, int car_db)
{
    char code[32];
    int id;
    int variant;
    int n;

    /* each player's car record is 96 bytes; its first halfword's low 12 bits number the car */
    id = g_gtmain_player_car_records[player][0];
    id &= 0xfff;
#if defined(VERSION_US) || defined(VERSION_EU)
    n = id * 53;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + ((struct DbHdr *)car_db)->ents[13].off + n * 8 - 400)));
#else
    n = id * 7;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + ((struct DbHdr *)car_db)->ents[13].off + n * 64 - 424)));
#endif
    if (g_gtmain_player_car_records[player][17] != 0) {
        code[4] = 'r';
        variant = find_car_index_by_code((int)code);
        if (variant >= 0) {
            id = variant;
        }
    }
    g_gtmain_player_car_ids[player] = id;
}
