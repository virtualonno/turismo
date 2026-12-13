#include <strings.h>
#include "gt_crt.h"
#include "heap.h"
#include "garage_save.h"
#include "save_icons.h"

#ifdef VERSION_US
#define SAVE_LOAD_RETURN_TO_MENU save_load_return_to_menu
#else
#define SAVE_LOAD_RETURN_TO_MENU save_load_return_to_menu
#endif
#include "mc_request.h"
#include "save_load_state.h"
#include "gtmenu_internal.h"

typedef struct {
    int top_left, bottom_right;
} SaveLoadBoxHalf;

typedef struct {
    SaveLoadBoxHalf lo;
    SaveLoadBoxHalf hi;
} SaveLoadBoxPair;

typedef struct {
    char *name;
    SaveLoadBoxPair *rect;
} SaveLoadPageEntry;

extern const char load_htm[];
extern const char save_htm[];
extern const char load_confirm_htm[];
extern const char save_confirm_htm[];
extern const char save_overwrite_htm[];
extern const char load_loading_htm[];
extern const char save_saving_htm[];
extern const char save_complete_htm[];
extern const char save_formatting_htm[];
extern const char load_nocard_htm[];
extern const char save_nocard_htm[];
extern const char load_cardbreak_htm[];
extern const char save_cardbreak_htm[];
extern const char load_format_htm[];
extern const char save_format_htm[];
extern const char load_error_htm[];
extern const char save_error_htm[];
extern const char save_full_htm[];
extern const char save_formaterror_htm[];
extern const char load_notfound_htm[];
extern int g_mc_rect_0[];
extern int g_mc_rect_1[];
extern int g_mc_rect_2[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_mc_rect_3[];
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
SaveLoadPageEntry k_gtmenu_west_load_page_entries[13] = {
    { (char *)load_htm, &g_mc_rect_0 },
    { (char *)load_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)load_loading_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)load_nocard_htm, &g_mc_rect_0 },
    { (char *)load_cardbreak_htm, &g_mc_rect_1 },
    { (char *)load_format_htm, &g_mc_rect_3 },
    { (char *)load_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
SaveLoadPageEntry k_gtmenu_west_save_page_entries[13] = {
    { (char *)save_htm, &g_mc_rect_0 },
    { (char *)save_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)save_saving_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)save_nocard_htm, &g_mc_rect_0 },
    { (char *)save_cardbreak_htm, &g_mc_rect_1 },
    { (char *)save_format_htm, &g_mc_rect_1 },
    { (char *)save_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
struct PulseState g_gtmenu_saveload_pulse_state = { 5, 100, -1 };
asm("\t.globl\tg_gtmenu_saveload_pulse_phase\n"
    "g_gtmenu_saveload_pulse_phase = g_gtmenu_saveload_pulse_state + 1\n");
#else
SaveLoadPageEntry g_gtmenu_mc_load_pages_jp[13] = {
    { (char *)load_htm, &g_mc_rect_0 },
    { (char *)load_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)load_loading_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)load_nocard_htm, &g_mc_rect_0 },
    { (char *)load_cardbreak_htm, &g_mc_rect_1 },
    { (char *)load_format_htm, &g_mc_rect_1 },
    { (char *)load_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
SaveLoadPageEntry g_gtmenu_mc_save_pages_jp[13] = {
    { (char *)save_htm, &g_mc_rect_0 },
    { (char *)save_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)save_saving_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)save_nocard_htm, &g_mc_rect_0 },
    { (char *)save_cardbreak_htm, &g_mc_rect_1 },
    { (char *)save_format_htm, &g_mc_rect_1 },
    { (char *)save_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
struct PulseState g_gtmenu_saveload_pulse_state = { 5, 100, -1 };
static int s_gtmenu_saveload_pulse_pad = 0;
asm("\t.globl\tg_gtmenu_saveload_pulse_phase\ng_gtmenu_saveload_pulse_phase = g_gtmenu_saveload_pulse_state + 1\n");
#endif
void load_menu_page(char *page_name);
void menu_play_sfx_gtmenu(int id);

int save_load_set_page_gtmenu(int page)
{
    SaveLoadPageEntry *tbl;

    g_gtmenu_saveload_state.page = page;
#if defined(VERSION_US) || defined(VERSION_EU)
    tbl = k_gtmenu_west_save_page_entries;
    if (g_gtmenu_saveload_state.mode == 0) {
        tbl = k_gtmenu_west_load_page_entries;
    }
#else
    tbl = g_gtmenu_mc_save_pages_jp;
    if (g_gtmenu_saveload_state.mode == 0) {
        tbl = g_gtmenu_mc_load_pages_jp;
    }
#endif
    tbl += page;
    *(SaveLoadBoxHalf *)g_gtmenu_saveload_state.box[0] = tbl->rect->lo;
    *(SaveLoadBoxHalf *)g_gtmenu_saveload_state.box[1] = tbl->rect->hi;
    g_gtmenu_saveload_state.wait = 4;
    g_gtmenu_saveload_state.ok_sound = 5;
    g_gtmenu_saveload_state.cursor = 0;
    g_gtmenu_saveload_state.cancel_sound = 3;
#if defined(VERSION_US) || defined(VERSION_EU)
    load_menu_page(tbl->name);
    if (page == SL_PAGE_OVERWRITE) {
        menu_play_sfx_gtmenu(6);
    }
#else
    if (page == SL_PAGE_OVERWRITE) {
        g_gtmenu_saveload_state.ok_sound = 6;
    }
    load_menu_page(tbl->name);
#endif
}

int save_load_goto_slot_select(void)
{
    return save_load_set_page_gtmenu(SL_PAGE_SLOT_SELECT);
}

static int save_load_goto_error(void)
{
    return save_load_set_page_gtmenu(SL_PAGE_IO_ERROR);
}

struct SaveLoadCursorView {
    short cursor;
    short mode;
    short page;
    short slot;
    char card_request[4];
};

extern struct SaveLoadCursorView g_gtmenu_saveload_cursor;
extern int g_gtmenu_saveload_mode;

void save_load_handle_card_status_gtmenu(int card_status, int next_page, int next_cursor)
{
    switch (card_status) {
    case MC_STATUS_NO_CARD:
        next_page = SL_PAGE_NO_CARD;
        next_cursor = (*(short *)&g_gtmenu_saveload_mode == 1);
        break;
    case MC_STATUS_IO_ERROR:
        next_page = SL_PAGE_CARD_BROKEN;
        next_cursor = 0;
        break;
    case MC_STATUS_UNFORMATTED:
        next_page = SL_PAGE_UNFORMATTED;
        next_cursor = (*(short *)&g_gtmenu_saveload_mode == 1);
        break;
    }
    save_load_set_page_gtmenu(next_page);
    g_gtmenu_saveload_cursor.cursor = next_cursor;
}

void save_load_poll_card_gtmenu(void)
{
    if (mc_request_poll(&g_gtmenu_saveload_mc_req) == MC_STATUS_NO_CARD) {
        g_gtmenu_saveload_mc_req.checking = 1;
        g_gtmenu_saveload_mc_req.ready_flag = 1;
    }
}

struct SaveLoadCardStatusView {
    short status;
    short pending_flag;
    short checking;
};

extern struct SaveLoadCardStatusView g_gtmenu_saveload_mc_status;

int save_load_check_card_inserted(void)
{
    int card_status;
    int inserted;

    card_status = g_gtmenu_saveload_mc_status.status;
    if (card_status == MC_STATUS_OK || card_status == MC_STATUS_UNFORMATTED) {
        save_load_set_page_gtmenu(SL_PAGE_SLOT_SELECT);
        inserted = 1;
    } else {
        inserted = 0;
    }
    return inserted;
}

extern int g_gtmenu_saveload_page;

int save_load_check_card_ready(void)
{
    int card_status;

    g_gtmenu_saveload_mc_status.pending_flag = 0;
    card_status = g_gtmenu_saveload_mc_status.status;
    if (card_status != MC_STATUS_BUSY) {
        g_gtmenu_saveload_mc_status.checking = 0;
    }
    switch (card_status) {
    case MC_STATUS_BUSY:
        return g_gtmenu_saveload_mc_status.checking;
    case MC_STATUS_UNFORMATTED:
        if (*(short *)&g_gtmenu_saveload_page != SL_PAGE_UNFORMATTED) {
            g_gtmenu_saveload_mc_status.checking = 1;
            save_load_handle_card_status_gtmenu(card_status, SL_PAGE_CONFIRM, 0);
            break;
        }
        /* fall through: already on unformatted page, treat card as ready */
    case MC_STATUS_OK:
        return 0;
    case MC_STATUS_NO_CARD:
        g_gtmenu_saveload_mc_status.checking = 1;
        /* fall through: switch to status error page via shared handler */
    case MC_STATUS_IO_ERROR:
        save_load_handle_card_status_gtmenu(card_status, SL_PAGE_CONFIRM, 0);
        break;
    }
    return 1;
}

int game_day_get(void);
void save_state_reset(void);
#if defined(VERSION_US) || defined(VERSION_EU)
int sound_apply_volume_options();
#endif
void save_load_buffer(int save_buf);

static void save_load_apply_loaded_data(void)
{
#ifdef VERSION_US
    extern void apply_loaded_save_us(int save_buf);
    apply_loaded_save_us(g_gtmenu_saveload_buf_ptr + 0x200);
#else
    save_load_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    sound_apply_volume_options();
#endif
    if (game_day_get() == 0) {
        save_state_reset();
        g_gtmenu_unlock_flags |= 0x10c40037;
    }
}

static int save_load_goto_error();
static void save_load_apply_loaded_data();
int SAVE_LOAD_RETURN_TO_MENU();
int save_checksum_ok(unsigned char *save);

void save_pack_buffer(GarageSave *save);
unsigned short jis_to_sjis(unsigned short jis);
void *gtzip_decompress(void *, void *, int);

struct SaveIconHeader {
    unsigned short magic;
    unsigned char icon, blocks;
    unsigned char title[64];
};

#if defined(VERSION_US) || defined(VERSION_EU)

void save_load_build_save_data(void)
{
    const unsigned char *title = (const unsigned char *)"\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1";
    unsigned char *save = (unsigned char *)g_gtmenu_saveload_buf_ptr;
    const unsigned char *name = title;
    int i;
    int code;
    crt_memset(save, 0, 0xa000);
    *(short *)save = 0x4353;
    save[2] = 0x13;
    save[3] = 5;
    i = 0;
    while ((unsigned int)i < strlen(name)) {
        code = (title[i] << 8) | title[i + 1];
        code = jis_to_sjis(code & 0x7f7f);
        code &= 0xffff;
        ((struct SaveIconHeader *)save)->title[i] = code >> 8;
        ((struct SaveIconHeader *)save)->title[i + 1] = code;
        i += 2;
    }
    gtzip_decompress(save + 0x60, k_gtmenu_mc_save_icon_data.game, 0x1a0);
    save_pack_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
}
#else

unsigned short jis_to_sjis(unsigned short);
void save_load_build_save_data(void)
{
    const unsigned char *title = (const unsigned char *)"\xa3\xc7\xa3\xd4\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf";
    
    unsigned char *save = (unsigned char *)g_gtmenu_saveload_buf_ptr;
    const unsigned char *name = title;
    int i;
    crt_memset(save, 0, 0xa000);
    *(short *)save = 0x4353;
    save[2] = 0x13;
    save[3] = 5;
    i = 0;
    while ((unsigned int)i < strlen(name)) {
        const unsigned char *src = title + i;
        int code = (unsigned short)jis_to_sjis(((src[0] << 8) | src[1]) & 0x7f7f);
        struct SaveIconHeader *dest = (struct SaveIconHeader *)(save + i);
        i += 2;
        dest->title[0] = code >> 8;
        dest->title[1] = code;
    }
    gtzip_decompress(save + 0x60, k_gtmenu_mc_save_icon_data.game, 0x1a0);
    save_pack_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
}
#endif

void save_load_poll_transfer(void)
{
    unsigned short mc_result;
    int saveload_mode;

    mc_result = *(unsigned short *)&g_mc_port_state;
    if (mc_result != 0) {
        if (mc_result == 1) {
            saveload_mode = *(short *)&g_gtmenu_saveload_mode;
            if (saveload_mode == 0) {
                if (save_checksum_ok(g_gtmenu_saveload_buf_ptr + 0x200) == 0) {
                    save_load_set_page_gtmenu(9);
                } else {
                    save_load_apply_loaded_data();
                    SAVE_LOAD_RETURN_TO_MENU();
                }
            } else {
                save_load_set_page_gtmenu(4);
            }
        } else {
            save_load_goto_error();
        }
    }
}

extern int g_gtmenu_saveload_slot;
int mc_format_slot(int slot);

int save_load_format_card(void)
{
    int slot;
    int next_page;

    slot = *(short *)&g_gtmenu_saveload_slot;
    if (mc_format_slot(slot << 2) == 0) {
        next_page = 0xb;
    } else {
        next_page = 1;
    }
    return save_load_set_page_gtmenu(next_page);
}

extern char g_gtmenu_saveload_pulse_phase;

void save_load_move_slot_gtmenu(int delta)
{
    int next_slot = *(short *)&g_gtmenu_saveload_slot + delta;
    if ((unsigned int)next_slot >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        *(short *)&g_gtmenu_saveload_slot = next_slot;
        g_gtmenu_saveload_pulse_phase = 100;
    }
}

#ifdef VERSION_US
void save_load_recheck_card_us(void)
#elif defined(VERSION_EU)
void save_load_start_check_eu(void)
#else
void save_load_start_check(void)
#endif
{
    short *mc = g_gtmenu_saveload_state.card;

    mc_request_finish(mc);
    mc_request_queue_check(mc, g_gtmenu_saveload_state.slot * 4);
    mc_request_poll(mc);
    g_gtmenu_saveload_state.checking = 1;
    save_load_set_page_gtmenu(1);
}

void save_load_handle_io_result_gtmenu(int io_result)
{
    int next_page;
    switch (io_result) {
    case MC_IO_NOT_FOUND:
        next_page = SL_PAGE_NOT_FOUND;
        break;
    case MC_IO_ERROR:
        next_page = SL_PAGE_IO_ERROR;
        break;
    case MC_IO_FULL:
        next_page = SL_PAGE_CARD_FULL;
        break;
    default:
        next_page = SL_PAGE_TRANSFERRING;
        break;
    }
    save_load_set_page_gtmenu(next_page);
}

#ifdef VERSION_US
const char k_gtmenu_mc_save_filename[20] = "BASCUS-94194GT";
#elif defined(VERSION_EU)
const char k_gtmenu_mc_save_filename[20] = "BESCES-00984GT";
#else
const char k_gtmenu_mc_save_filename[20] = "BISCPS-10045GT";
#endif
int save_load_goto_slot_select();
void save_load_build_save_data();

void save_load_confirm_action(void)
{
    void *p;
    int buffer_ptr;

    p = g_gtmenu_saveload_cursor.card_request;
    buffer_ptr = g_gtmenu_saveload_buf_ptr;
    if (g_gtmenu_saveload_cursor.cursor == 0) {
        if (g_gtmenu_saveload_cursor.mode == 0) {
            save_load_handle_io_result_gtmenu(mc_request_read(p, k_gtmenu_mc_save_filename, buffer_ptr, 5));
        } else {
            save_load_build_save_data();
            if (g_gtmenu_saveload_cursor.page != 1 || mc_file_exists(p, k_gtmenu_mc_save_filename) == 0) {
                save_load_handle_io_result_gtmenu(mc_request_write(p, k_gtmenu_mc_save_filename, buffer_ptr, 5));
            } else {
                save_load_set_page_gtmenu(2);
                g_gtmenu_saveload_cursor.cursor = 1;
            }
        }
    } else {
        save_load_goto_slot_select();
    }
}

int save_load_retry_or_exit(void)
{
    int cursor;
    int result;

    cursor = *(short *)&g_gtmenu_saveload_cursor;
    if (cursor == 0) {
        result = save_load_goto_slot_select();
    } else {
        result = SAVE_LOAD_RETURN_TO_MENU();
    }
    return result;
}

int save_load_retry_or_exit();

int save_load_confirm_format(void)
{
    int saveload_mode;
    int result;
    int cursor;

    saveload_mode = *(short *)&g_gtmenu_saveload_mode;
    if (saveload_mode == 0) {
        result = save_load_retry_or_exit();
    } else {
        cursor = *(short *)&g_gtmenu_saveload_cursor;
        if (cursor == 0) {
            result = save_load_set_page_gtmenu(5);
        } else {
            result = save_load_goto_slot_select();
        }
    }
    return result;
}

void save_load_move_cursor_gtmenu(int delta)
{
    int next_cursor = *(short *)&g_gtmenu_saveload_cursor + delta;
    if ((unsigned int)next_cursor >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        *(short *)&g_gtmenu_saveload_cursor = next_cursor;
        g_gtmenu_saveload_pulse_phase = 100;
    }
}

extern int g_gtmenu_saveload_ok_sfx;
extern short g_gtmenu_saveload_cancel_sfx;

void save_load_dispatch_choice_gtmenu(MenuEvent *evt, void (*on_move)(int), void (*on_ok)(void), void (*on_cancel)(void))
{
    if (evt->type != MENU_EVENT_PAD_PRESS) {
        return;
    }
    if ((unsigned int)evt->buttons & 0x0080) {
        on_move(-1);
    } else if ((unsigned int)evt->buttons & 0x0020) {
        on_move(1);
    } else if ((unsigned int)evt->buttons & 0x9000) {
        menu_play_sfx_gtmenu(g_gtmenu_saveload_cancel_sfx);
        on_cancel();
    } else if ((unsigned int)evt->buttons & 0x6000) {
        menu_play_sfx_gtmenu(*(short *)&g_gtmenu_saveload_ok_sfx);
        on_ok();
    }
}

int save_load_wait_button(MenuEvent *evt, int on_press)
{
    int result;
    int sfx_id;

    if (evt->type == MENU_EVENT_PAD_PRESS) {
        result = (unsigned int)evt->buttons & 0xf000;
        if (result != 0) {
            sfx_id = *(short *)&g_gtmenu_saveload_ok_sfx;
            menu_play_sfx_gtmenu(sfx_id);
            result = ((int (*)())on_press)();
        }
    } else {
        result = 0x18;
    }
    return result;
}

#ifdef VERSION_US
int save_load_wait_exit_us(MenuEvent *evt)
#else
int save_load_wait_exit(MenuEvent *evt)
#endif
{
    return save_load_wait_button(evt, (int)SAVE_LOAD_RETURN_TO_MENU);
}

int save_load_wait_slot_select(MenuEvent *evt)
{
    return save_load_wait_button(evt, (int)save_load_goto_slot_select);
}

#if defined(VERSION_US) || defined(VERSION_EU)
void save_load_update(MenuEvent *evt)
{
    if (g_gtmenu_saveload_state.wait != 0)
        return;

    switch (g_gtmenu_saveload_state.page) {
    case SL_PAGE_SLOT_SELECT:
#ifdef VERSION_US
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_recheck_card_us, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
#else
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_start_check_eu, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
#endif
        break;
    case SL_PAGE_CONFIRM:
    case SL_PAGE_OVERWRITE:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, save_load_confirm_action, (void (*)(void))save_load_goto_slot_select);
        break;
    case SL_PAGE_TRANSFERRING:
        save_load_poll_transfer();
        break;
    case SL_PAGE_COMPLETE:
#ifdef VERSION_US
        save_load_wait_exit_us(evt);
#else
        save_load_wait_exit(evt);
#endif
        break;
    case SL_PAGE_FORMATTING:
        save_load_format_card();
        break;
    case SL_PAGE_NOT_FOUND:
        if (!save_load_check_card_ready())
            save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_NO_CARD:
        if (!save_load_check_card_inserted())
            save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_CARD_FULL:
    case SL_PAGE_FORMAT_ERROR:
        save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_UNFORMATTED:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_confirm_format, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case SL_PAGE_CARD_BROKEN:
    case SL_PAGE_IO_ERROR:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_retry_or_exit, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    }
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
int SAVE_LOAD_RETURN_TO_MENU(void);

void save_load_update(MenuEvent *evt)
{
    if (g_gtmenu_saveload_state.wait != 0)
        return;

    switch (g_gtmenu_saveload_state.page) {
    case SL_PAGE_SLOT_SELECT:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_start_check, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case SL_PAGE_CONFIRM:
    case SL_PAGE_OVERWRITE:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, save_load_confirm_action, (void (*)(void))save_load_goto_slot_select);
        break;
    case SL_PAGE_TRANSFERRING:
        save_load_poll_transfer();
        break;
    case SL_PAGE_COMPLETE:
        save_load_wait_exit(evt);
        break;
    case SL_PAGE_FORMATTING:
        save_load_format_card();
        break;
    case SL_PAGE_NOT_FOUND:
        if (!save_load_check_card_ready())
            save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_NO_CARD:
        if (!save_load_check_card_inserted())
            save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_CARD_FULL:
    case SL_PAGE_FORMAT_ERROR:
        save_load_wait_slot_select(evt);
        break;
    case SL_PAGE_UNFORMATTED:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_confirm_format, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case SL_PAGE_CARD_BROKEN:
    case SL_PAGE_IO_ERROR:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_retry_or_exit, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    }
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif

void save_load_draw(MenuEvent *event);
void save_load_update(MenuEvent *evt);

void save_load_event(MenuEvent *event)
{
    save_load_poll_card_gtmenu();
    save_load_update(event);
    save_load_draw(event);
}

void save_load_open(int mode)
{
    crt_memset(&g_gtmenu_saveload_state, 0, sizeof(g_gtmenu_saveload_state));
    g_gtmenu_saveload_state.mode = mode;
    mc_request_init(g_gtmenu_saveload_state.card);
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = (mode != 0) ? 5 : 4;
    upload_kanji_vram();
    save_load_set_page_gtmenu(0);
    g_gtmenu_saveload_buf_ptr = heap_alloc(0xa000);
}

extern int g_gtmenu_saveload_prev_handler;
void load_menu_page(char *page_name);

int save_load_return_to_menu(void)
{
    mc_request_finish(&g_gtmenu_saveload_mc_req);
    heap_free(g_gtmenu_saveload_buf_ptr);
    g_gtmenu_active_event_handler = (void (*)(MenuEvent *))g_gtmenu_saveload_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 3;
    load_menu_page("LOADSAVE.HTM");
}

void save_load_enter(int mode)
{
    int *handler = (int *)&g_gtmenu_active_event_handler;
    int prev;

    prev = *handler;
    *handler = (int)save_load_event;
    g_gtmenu_saveload_prev_handler = prev;
    save_load_open(mode);
}
