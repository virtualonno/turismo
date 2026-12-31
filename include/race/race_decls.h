#ifndef GT_RACE_DECLS_H
#define GT_RACE_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

/* One best time: the holder's name, the time in ms (0: no record) and the car's id.
 * Each course's 180-byte ranking block holds the best lap, then eight best totals by ascending time. */
struct TimeRecord {
    char name[4];
    unsigned int time;
    unsigned short car;
    char pad_0[10];
};
struct MenuInput;
struct MenuList;
struct BannerSlot;

extern int g_gtmain_ai_trail_boost_peak_gap;
extern unsigned char g_gtmain_arcade_records_bss[];
extern int g_gtmain_catchup_boost_peak_gap;
extern const char *speed_test_titles[3];
extern char **g_gtmain_arcade_class_pools_ptrs[4];
extern int *g_gtmain_arcade_class_times_ptrs[3];
extern RECT g_gtmain_glyph_cache_vram_rect;
extern unsigned char g_gtmain_front_tire_grip_mult[4];
extern int menu_call_callback(int (*fn)(void));
extern char g_gtmain_mirror_inner_frame_rect[8];
extern char g_gtmain_mirror_outer_frame_rect[8];
extern int draw_race_hud(int ot);
extern short k_gtmain_transmission_right_rect[4];
extern int g_gtmain_race_order_list_head;
extern void result_draw_time_row(int ot, int x, int y, const char *text, int fade, int slide,
                   int record, int lap, int alternate);
extern void speed_test_draw(void);
extern int menu_list_update(struct MenuList *list, struct MenuInput *input);
int arcade_entry_unlocked(int idx);
extern void carcade_abort_read(void);
extern int carcade_read_maker_step(int maker, int player);
extern void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner);

#endif
