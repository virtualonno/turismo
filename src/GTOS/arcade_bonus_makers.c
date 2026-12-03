#include "arcade_bonus.h"
#include "arcade_unlock.h"
/* Arcade bonus makers: how many of arcade entries 8 to 11 are unlocked. */

int arcade_bonus_maker_count(void)
{
    int count;
    int idx;

    count = 0;
    idx = 0;
    do {
        count = count + arcade_entry_unlocked(idx + 8);
        ++idx;
    } while ((unsigned char)(idx < 4) != 0);
    return count;
}

/* Arcade Mode Ending Movie unlock: every arcade entry from 4 to 11 has all three of its
   results at 2 or more. */

extern unsigned char g_gtmain_arcade_records_bss[];

int arcade_ending_unlocked(void)
{
    int course;
    int row;
    int flag;
    int end;

    course = 0;
    row = (int)g_gtmain_arcade_records_bss;
    do {
        flag = row + 0x8fc;
        end = row + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag < 2) == 0) {
                ++flag;
            } else {
                return 0;
            }
        } while ((unsigned char)(flag < end) != 0);
        ++course;
        row += 4;
    } while ((unsigned char)(course < 8) != 0);
    return 1;
}

/* GT Hi-Fi unlock: every arcade entry from 4 to 11 has all three of its results at 4 or more. */

int arcade_hifi_unlocked(void)
{
    int course;
    int row;
    int flag;
    int end;

    course = 0;
    row = (int)g_gtmain_arcade_records_bss;
    do {
        flag = row + 0x8fc;
        end = row + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag < 4) == 0) {
                ++flag;
            } else {
                return 0;
            }
        } while ((unsigned char)(flag < end) != 0);
        ++course;
        row += 4;
    } while ((unsigned char)(course < 8) != 0);
    return 1;
}
