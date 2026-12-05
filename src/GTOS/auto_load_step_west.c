#if defined(VERSION_US) || defined(VERSION_EU)
#include <stdio.h>
#include <string.h>
#include "memory_card_state.h"

#ifdef VERSION_US
const char k_gtos_lang_screen_empty_title_us[8] = "";
#else
const char k_gtos_lang_screen_empty_title_us[8] = "";
#endif
extern unsigned short g_mc_port_state;
extern struct MemoryCardState g_gtos_mc_op_ctx;
/* Declare the full 1200-byte size of the external memory-card state block. */
asm("\t.extern\tg_gtos_mc_op_ctx, 1200\n");
int mc_step(void);

enum {
    AL_MC_STAT_BUSY = 0,
    AL_MC_STAT_OK = 1,
    AL_MC_STAT_ERROR = 2,
    AL_MC_STAT_NO_CARD = 3,
    AL_MC_STAT_NEW_CARD = 4,
    AL_MC_STAT_UNFORMATTED = 5
};

enum {
    AL_STAGE_INIT_SLOT = 0,
    AL_STAGE_FIND_FILE = 1,
    AL_STAGE_LOAD_FILE = 2,
    AL_STAGE_FINISH = 3
};

void auto_load_poll_card(void)
{
    int status;
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    mc_step();
    status = g_mc_port_state;
    switch (status) {
    case AL_MC_STAT_BUSY: break;
    case AL_MC_STAT_OK: card->status = status; break;
    case AL_MC_STAT_ERROR: card->status = status; break;
    case AL_MC_STAT_NO_CARD: card->status = status; break;
    case AL_MC_STAT_NEW_CARD: card->status = status; break;
    case AL_MC_STAT_UNFORMATTED: card->status = status; break;
    }
}

#ifdef VERSION_US
extern int g_gtos_autoload_timer_us, g_gtos_autoload_step_us;
extern unsigned char g_gtos_autoload_result_us;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_us)
#define AL_RESULT g_gtos_autoload_result_us
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_us)
#else
extern int g_gtos_autoload_timer_us, g_gtos_autoload_step_us;
extern unsigned char g_gtos_autoload_result_eu;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_us)
#define AL_RESULT g_gtos_autoload_result_eu
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_us)
#endif

#define MC g_gtos_mc_op_ctx

void auto_load_poll_card(void);
void mc_select_port(int);
struct DIRENTRY;
int mc_list_files(struct DIRENTRY *);
void mc_clear_save_buffer(void);
int mc_read_blocks(int, const char *, void *, int);
int game_data_unpack(int);
void apply_volume(void);

int auto_load_step(void)
{
    int ret = 1;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;
    const char *error;
    int i;

    if (AL_TIMER) {
        AL_TIMER--;
        return AL_RESULT;
    }

    switch (AL_STEP) {
    case AL_STAGE_INIT_SLOT:
        MC.port = 0;
        mc_select_port(0);
        mc_step();
        AL_STEP = AL_STAGE_FIND_FILE;
        MC.status = AL_MC_STAT_BUSY;
        printf("AUTO LOAD : set slot 1\n");
        break;
    case AL_STAGE_FIND_FILE:
        auto_load_poll_card();
        switch (MC.status) {
        case AL_MC_STAT_ERROR:
        case AL_MC_STAT_NO_CARD:
        case AL_MC_STAT_UNFORMATTED:
            printf("AUTO LOAD : not OK slot 1(check).\n");
            error = "AUTO LOAD : not OK slot 1.\n";
            ret = 1;
            AL_STEP = AL_STAGE_FINISH;
            AL_RESULT = ret;
            AL_TIMER = 60;
            break;
        case AL_MC_STAT_OK:
            MC.num_files = mc_list_files((struct DIRENTRY *)mc->entries);
            for (i = 0; i < mc->num_files; i++) {
                printf("     %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                if (strcmp(mc->filename, mc->entries[i].name) == 0) {
                    printf("  file found.\n");
                    mc->blocks = (mc->entries[i].size + 8191) / 8192;
                    AL_STEP = AL_STAGE_LOAD_FILE;
                    AL_RESULT = 2;
                    AL_TIMER = 2;
                    ret = 2;
                    goto done;
                }
            }
            printf("AUTO LOAD : file not found.\n");
            return 4;
        default:
            return ret;
        }
        break;
    case AL_STAGE_LOAD_FILE:
        auto_load_poll_card();
        if (MC.status != AL_MC_STAT_OK) {
            error = "AUTO LOAD : not OK slot 1(after ok).\n";
        } else {
            mc_clear_save_buffer();
            printf("AUTO LOAD : loading game.\n");
            if (mc_read_blocks(MC.port, MC.filename, mc->buf, MC.blocks) == 0) {
                error = "AUTO LOAD : game load error.\n";
            } else {
                printf("AUTO LOAD : checking data.\n");
                if (game_data_unpack((int)(mc->buf + 512)) == 0) {
                    error = "AUTO LOAD : game data error.\n";
                } else {
                    printf("AUTO LOAD : ok.\n");
                    ret = 3;
                    apply_volume();
                    AL_STEP = AL_STAGE_FINISH;
                    AL_RESULT = 3;
                    AL_TIMER = 60;
                    break;
                }
            }
        }
        printf(error);
        ret = 5;
        AL_STEP = AL_STAGE_FINISH;
        AL_RESULT = ret;
        AL_TIMER = 60;
        break;
    default:
        ret = 4;
        break;
    }
done:
    return ret;
}
#endif

#ifdef VERSION_WEST
#include "memory_card_state.h"
#include "region.h"

extern int g_gtos_autoload_timer_us;
extern int g_gtos_autoload_step_us;
extern int g_gtos_mc_busy_vsync_cb;
extern char g_gtos_mc_save_area[];
extern struct MemoryCardState g_gtos_mc_op_ctx;
void mc_init_save_header(void);

enum {
    MC_AUTOLOAD_MODE_GAME = 0
};

int mc_setup_auto_load(void)
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    card->buf = g_gtos_mc_save_area;
    card->blocks = 5;
    card->is_load = 1;
    card->mode = MC_AUTOLOAD_MODE_GAME;
    card->filename = SAVE_PRODUCT_CODE;
    *(char *)&g_gtos_autoload_timer_us = 0;
    *(char *)&g_gtos_autoload_step_us = 0;
    mc_init_save_header();
    g_gtos_mc_busy_vsync_cb = 0;
    return 0;
}
#endif

#ifdef VERSION_WEST
#include <sys/types.h>
#include <stdio.h>
#include "menu_input.h"
#include "gt_screen_descriptor.h"
#include "screen_rect.h"

struct MenuContext;
extern struct MenuContext *g_gtos_active_menu_ctx;
extern void *g_gtos_lang_select_screen_us[7];
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern signed char g_gtos_autoload_display_state_us;
extern unsigned char g_gtos_us_selected_language;
extern char g_gtos_lang_select_skip_flag;
extern const char k_gtos_lang_screen_empty_title_us[];
extern char g_gtos_loc_str_autoload_base_us[];

int auto_load_step(void);
int menu_stack_push(struct GTScreenDescriptor *screen);
int menu_palette_color(int, int);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);
int mc_setup_auto_load(void);

signed char g_gtos_lang_select_state_us[4] = { 1, 0, 0, 0 };
ScreenOffset g_gtos_lang_cursor_offsets_us[6] = {
    { 0, 0 }, { 0x00b8, 0x0029 }, { 0x00b8, 0x004b }, { 0x00b8, 0x006d }, { 0x00b8, 0x008e }, { 0x00b8, 0x00b0 }
};
asm("\t.globl\tg_gtos_lang_select_skip_flag\n"
    "g_gtos_lang_select_skip_flag = g_gtos_lang_select_state_us + 1\n");

enum {
    AUTO_LOAD_DONE = 4,
    AUTOLOAD_DISP_CHECKING = 1,
    AUTOLOAD_DISP_LOADING = 2,
    AUTOLOAD_DISP_LOADED = 3,
    AUTOLOAD_DISP_FAILED = 5
};

int auto_load_update(void)
{
    int ret = 0;

    if (((struct InputState *)g_gtos_active_menu_ctx)->active != 0) {
        int res = auto_load_step();
        g_gtos_autoload_display_state_us = res;
        if (res == AUTO_LOAD_DONE) {
            if (g_gtos_lang_select_skip_flag != 0) {
                ret = 3;
                menu_stack_push(&g_gtos_exit_screen);
            } else {
                ret = 3;
                menu_stack_push((struct GTScreenDescriptor *)g_gtos_lang_select_screen_us);
                if ((g_gtos_lang_select_state_us[0] = g_gtos_us_selected_language) == 0) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return ret;
}

int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade)
{
    char *first;
    char *second;
    ScreenRect rect;

    ot -= 8;
    font_set_tint(menu_palette_color(6, fade >> 1));
    font_set_face(2);
    font_set_mode(0);
    first = g_gtos_loc_str_autoload_base_us;
    switch (g_gtos_autoload_display_state_us) {
    case AUTOLOAD_DISP_CHECKING:
        second = first + 143;
        break;
    case AUTOLOAD_DISP_FAILED:
        second = first + 754;
        break;
    case AUTOLOAD_DISP_LOADING:
        second = first + 910;
        break;
    case AUTOLOAD_DISP_LOADED:
        second = first + 933;
        break;
    default:
        second = k_gtos_lang_screen_empty_title_us;
        first = second;
        break;
    }
    font_print_string((int)ot, x + 160 - (font_string_width(2, first) >> 1), y + 110, (int)first);
    font_print_string((int)ot, x + 160 - (font_string_width(2, second) >> 1), y + 134, (int)second);
    {
        short left = x;
        short top = y;
        short right = x + 319;
        short bottom = y + 239;
        ScreenRect corners = { left, top, right, bottom };
        rect = corners;
    }
    draw_rect_poly(ot, (unsigned int *)&rect, 0);
    return 0;
}

int auto_load_enter(void)
{
    mc_setup_auto_load();
    printf("init auto load.\n");
    return 0;
}
#endif

#include "menu_input.h"
#include "screen_rect.h"

struct GTScreenDescriptor;
int menu_stack_push(struct GTScreenDescriptor *screen);
void menu_play_sfx(int index);
void shell_xa_poll(void);
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

#ifdef VERSION_EU
extern signed char g_gtos_lang_select_state_us[];
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern struct InputState *g_gtos_eu_active_input_state_ptr;

int language_select_update(void)
{
    struct InputState *input = g_gtos_eu_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_stack_push(&g_gtos_exit_screen);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_us[0] <= 0) {
                    g_gtos_lang_select_state_us[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_us[0] >= 6) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return result;
}

extern ScreenOffset g_gtos_lang_cursor_offsets_us[];

int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_us[g_gtos_lang_select_state_us[0]];
    ScreenRect rect;
    ScreenRect bounds;
    unsigned int color;
    int ink;

    bounds.x0 = offset->x + x - 2;
    bounds.y0 = offset->y + y - 2;
    bounds.x1 = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.y1 = offset->y + y + 24;

    rect = bounds;
    draw_rect_poly(layer, (unsigned int *)&rect, color);
    add_tpage_prim(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif

#ifdef VERSION_US
extern signed char g_gtos_lang_select_state_us[];
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern struct InputState *g_gtos_us_active_input_state_ptr;

int language_select_update(void)
{
    struct InputState *input = g_gtos_us_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_stack_push(&g_gtos_exit_screen);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_us[0] <= 0) {
                    g_gtos_lang_select_state_us[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_us[0] >= 6) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return result;
}

extern ScreenOffset g_gtos_lang_cursor_offsets_us[];

int language_select_draw_us(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_us[g_gtos_lang_select_state_us[0]];
    ScreenRect rect;
    ScreenRect bounds;
    unsigned int color;
    int ink;

    bounds.x0 = offset->x + x - 2;
    bounds.y0 = offset->y + y - 2;
    bounds.x1 = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.y1 = offset->y + y + 24;

    rect = bounds;
    draw_rect_poly(layer, (unsigned int *)&rect, color);
    add_tpage_prim(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void shell_xa_play(int track_id);

int language_select_enter(void)
{
    shell_xa_play(6);
    return 0;
}
#endif

/* Loads the language screen's picture and the chosen language's text from
   the arcade archive. */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "carcade.h"

extern char g_gtos_localized_text_buf[];
extern unsigned char g_gtos_eu_selected_language;
extern char g_gtos_eu_shared_scratch_buf[];
extern char g_gtos_eu_mc_save_area[];
struct ArchiveHeader;
void cd_set_mode(unsigned char mode);
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
void *archive_read_entry(char *path, struct ArchiveHeader *hdr, int base_lba, int index, void *dst, unsigned int size);
void load_tim(int *tim, int clut_xy, int clut_wh, int image_xy, int image_wh, int image_first);
int crt_getenv(int name);

void language_select_load(void)
{
    char *file;
    int name;
    CarcadeIndex *index;
    int base;
    int path;
    char *tim;
    int size;
    int entry;
    int text_path;
    int align;

    cd_set_mode(0x80);
    file = "arcade2.file";
    name = crt_getenv((int)file);
    index = (CarcadeIndex *)archive_read_header((char *)name, &base, g_gtos_eu_mc_save_area, 0x1000);
    size = index->entries[22].f8;
    path = crt_getenv((int)file);
    tim = g_gtos_eu_shared_scratch_buf;
    align = -4;
    archive_read_entry((char *)path, (struct ArchiveHeader *)index, base, 22, tim, size + 3 & align);
    load_tim((int *)tim, 0xff0300, -1, 0x300, -1, 1);
    entry = (g_gtos_eu_selected_language << 1) + 11;
    size = index->entries[entry].f8;
    text_path = crt_getenv((int)file);
    archive_read_entry((char *)text_path, (struct ArchiveHeader *)index, base, entry, g_gtos_localized_text_buf, size + 3 & align);
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
extern signed char g_gtos_lang_select_state_us[];
extern char g_gtos_lang_select_skip_flag;
#ifdef VERSION_US
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_us(unsigned int *ot, int x, int y, int fb_y, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_us[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)language_select_update, (void *)language_select_draw_us,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#else
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_us[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)language_select_update, (void *)language_select_draw_eu,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#endif
struct GTScreenDescriptor;
extern struct GTScreenDescriptor g_gtos_root_screen;
extern char g_gtos_lang_select_menu_ctx_buf[];
struct MenuContext;
struct GTScreenDescriptor;
void language_select_load(void);
void root_screen_set_child(int);
void menu_first_screen(struct MenuContext *menu, struct GTScreenDescriptor *screen);
int menu_run(void);
void music_file_init(void);
void cd_pause(int);

int language_select(int skip_language)
{
    g_gtos_lang_select_skip_flag = skip_language;
    root_screen_set_child((int)g_gtos_auto_load_screen);
    menu_first_screen((struct MenuContext *)g_gtos_lang_select_menu_ctx_buf, &g_gtos_root_screen);
    language_select_load();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("language select : %d\n", g_gtos_lang_select_state_us[0]);
    return g_gtos_lang_select_state_us[0];
}
#endif
