#include "gt_config.h"
#include "gtmenu_internal.h"
#include "flush_menu_frames.h"


#if GT_LOCALE_WEST
#define ENTRY_BGM_SWITCH bgm_change_west
void bgm_change_west(int idx);
void page_set_hifi_locked(int);
int get_race_trophy(int);
#define LICENSE_MENU_BGM 3
#else
#define ENTRY_BGM_SWITCH bgm_switch
#define LICENSE_MENU_BGM 2
#endif

/* Dispatches a GT Mode entry mode to its destination .HTM page id, saving the
 * previous page id and switching page-entry BGM (entry mode != destination page id,
 * e.g. entry mode 8 opens LICENSE-B.HTM as destination page 9). */
enum {
    MENU_ENTRY_LOAD_SAVE = 3,
    MENU_ENTRY_MAP = 4,
    MENU_ENTRY_GO_RACE = 5,
    MENU_ENTRY_GT_LEAGUE = 7,
    MENU_ENTRY_LICENSE_B = 8,
    MENU_ENTRY_LICENSE_A = 9,
    MENU_ENTRY_LICENSE_IA = 0xa,
    MENU_ENTRY_TIME_TRIAL = 0xc,
    MENU_ENTRY_SPECIAL_EVENTS = 0xd,
    MENU_ENTRY_SPOT_RACE = 0xe,
    MENU_ENTRY_MACHINE_TEST = 0x10,
    MENU_ENTRY_SPECIAL_EVENTS_2 = 0x11,
    MENU_ENTRY_HIFI = 0x12
};

void open_menu_entry_page(int entry_mode)
{
    const char *page_path;

    switch (entry_mode) {
    case MENU_ENTRY_LICENSE_B: { /* entry: License B -> destination page 9 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 9;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "LICENSE-B.HTM";
        break;
    }
    case MENU_ENTRY_LICENSE_A: { /* entry: License A -> destination page 10 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0xa;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "LICENSE-A.HTM";
        break;
    }
    case MENU_ENTRY_LICENSE_IA: { /* entry: License IA -> destination page 11 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0xb;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "LICENSE-IA.HTM";
        break;
    }
    case MENU_ENTRY_GT_LEAGUE: { /* entry: GT League -> destination page 13 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0xd;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "GTF-GT.HTM";
        break;
    }
    case MENU_ENTRY_TIME_TRIAL: { /* entry: Time Trial -> destination page 0x2c */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x2c;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        game_day_advance(1);
        page_path = "GTF-TT.HTM";
        break;
    }
    case MENU_ENTRY_SPECIAL_EVENTS: { /* entry: Special Events -> destination page 0x12 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x12;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "GTF-SPECIAL.HTM";
        break;
    }
#if GT_LOCALE_WEST
    case MENU_ENTRY_SPECIAL_EVENTS_2: {
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x13;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_set_hifi_locked(1);
        if (get_race_trophy(3) == 1) {
            page_set_hifi_locked(0);
        }
        page_path = "GTF-SPECIAL2.HTM";
        break;
    }
    case MENU_ENTRY_HIFI: {
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x27;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "GTF-HIFI.HTM";
        break;
    }
#endif
    case MENU_ENTRY_MACHINE_TEST: { /* entry: Machine Test -> destination page 0x28 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x28;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "TEST.HTM";
        break;
    }
    case MENU_ENTRY_SPOT_RACE: { /* entry: Spot Race -> destination page 0x21 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x21;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "GTF-SPOT.HTM";
        break;
    }
    case MENU_ENTRY_MAP: { /* entry: Map -> destination page 1 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 1;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(1);
        page_path = "map.htm";
        break;
    }
    case MENU_ENTRY_GO_RACE: { /* entry: Go Race hub -> destination page 0xc */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0xc;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(LICENSE_MENU_BGM);
        page_path = "GTF.HTM";
        break;
    }
    case MENU_ENTRY_LOAD_SAVE: { /* entry: Load/Save -> destination page 3 */
        unsigned short previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 3;
        g_gtmenu_prev_page_id = previous_page;
        ENTRY_BGM_SWITCH(0);
        page_path = "loadsave.htm";
        break;
    }
    default: {
        unsigned short previous_page;
        page_path = "title.htm";
        previous_page = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x28f;
        g_gtmenu_prev_page_id = previous_page;
        break;
    }
    }
    load_menu_page(page_path);
}
