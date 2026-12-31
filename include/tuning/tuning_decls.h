#ifndef GT_TUNING_DECLS_H
#define GT_TUNING_DECLS_H

#include "ui/gt_screen_descriptor.h"
#include "ui/scroll_menu.h"

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupRowBounds;

extern struct GTScreenDescriptor tuning_screen;
extern short k_gtos_part_check_categories[16];
extern struct ScrollMenuItem tune_pit_items[5];
extern struct ScrollMenuItem tune_file_items[5];
extern char *tune_pit_help[5];
extern char *tune_file_help[5];
extern struct ScrollMenu tune_file_menu;
extern struct GTScreenDescriptor tune_pit_screen;
extern char k_gtmain_jp_qualify_pit_title[];
extern char k_gtmain_jp_help_start_qualify[];
extern char k_gtmain_jp_help_exit_race[];
extern char k_gtmain_jp_help_entry_list[];

#endif
