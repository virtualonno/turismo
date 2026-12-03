#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "gt_crt.h"

unsigned short g_gtmenu_mc_active_channel = 0;
unsigned short g_gtmenu_mc_fsm_state = 0;
unsigned short g_gtmenu_mc_last_result = 3;
asm("\t.globl\tg_mc_port_state\ng_mc_port_state = g_gtmenu_mc_last_result\n");
static unsigned short g_gtmenu_mc_loaded_flag = 0;
static short g_gtmenu_mc_last_ev_bits = 0;
int mc_slot_to_channel();
void mc_select_slot(int slot)
{
    *(short *)&g_gtmenu_mc_active_channel = (short)mc_slot_to_channel(slot);
    *(short *)&g_gtmenu_mc_loaded_flag = 0;
}


char *mc_format_path_gtmenu(char *dst, char *name)
{
    int v = g_gtmenu_mc_active_channel;
    crt_sprintf_gtos_alias(dst, "bu%d%d:%s", (v >> 4) & 1, v & 3, name);
    return dst;
}

extern int g_gtmenu_mc_open_fd;

int mc_open_file_gtmenu(int filename, int open_mode)
{
    int fd;
    int path_buf[8];

    mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    fd = open((int)&path_buf, open_mode);
    g_gtmenu_mc_open_fd = fd;
    return fd;
}

int mc_close_file(void)
{
    close(g_gtmenu_mc_open_fd);
    return 0;
}

int mc_close_file();
int mc_poll_events_gtmenu(int mode);
int mc_decode_event_status();

static int mc_step_state(void)
{
    int ev;
    int ev16;
    int state;
    int status;

    ev = mc_poll_events_gtmenu(0);
    state = (unsigned short)g_gtmenu_mc_fsm_state;
    ev16 = ev & 0xffff;
    g_gtmenu_mc_last_ev_bits = ev;
    switch (state) {
    case 1:
    case 3:
    case 6:
    case 8:
        status = mc_decode_event_status(ev16 & 0xf0);
        break;
    case 2:
    case 4:
    case 5:
    case 7:
    case 9:
    case 10:
        status = mc_decode_event_status(ev16 & 0xf);
        break;
    case 0:
        _card_info(g_gtmenu_mc_active_channel);
        state = 1;
    default:
        status = 0;
        break;
    }
    if (status != 0 && (state == 6 || state == 8)) {
        state = mc_close_file();
    }
    switch (status) {
    case 0:
        break;
    case 1:
        if (state != 3) {
            if (g_gtmenu_mc_loaded_flag == 0) {
                _card_load(g_gtmenu_mc_active_channel);
                state = 3;
            } else {
                state = 0;
            }
        } else {
            g_gtmenu_mc_loaded_flag = 1;
            state = 0;
        }
        break;
    case 4:
        if (state == 1) {
            g_gtmenu_mc_loaded_flag = 0;
            _card_clear(g_gtmenu_mc_active_channel);
            state = 2;
        } else {
            state = 0;
            status = 5;
        }
        break;
    case 3:
        state = 0;
        break;
    default:
        state = 0;
        break;
    }
    g_gtmenu_mc_fsm_state = state;
    *(short *)&g_gtmenu_mc_last_result = status;
    return state;
}

static int mc_step_state();
int mc_poll_state_gtmenu(void)
{
    int state;
    unsigned int v2;

    state = mc_step_state();
    v2 = *(unsigned short *)&g_gtmenu_mc_last_result;
    if (state == 3 && v2 == 1) {
        state = mc_step_state();
    }
    return state;
}

extern int g_gtmenu_mc_wait_idle_cb;
extern unsigned short g_mc_port_state;
int mc_poll_state_gtmenu();

int mc_wait_idle_gtmenu(void)
{
    int idle_cb;

    for (;;) {
        if (mc_poll_state_gtmenu() != 0) {
            idle_cb = g_gtmenu_mc_wait_idle_cb;
            if (idle_cb != 0) {
                ((int (*)())idle_cb)();
            }
            VSync(0);
            continue;
        }
        break;
    }
    return *(unsigned short *)&g_mc_port_state;
}

int mc_format_card(void)
{
    int path;
    int path_buf[8];

    mc_poll_events_gtmenu(0);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, "");
    format(path);
    *(short *)&g_gtmenu_mc_fsm_state = 5;
    return 5;
}

static int mc_erase_file(int filename)
{
    int path;
    int path_buf[8];

    mc_poll_events_gtmenu(0);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    erase(path);
    *(short *)&g_gtmenu_mc_fsm_state = 4;
    return 4;
}

static int mc_rename_file(int old_name, int new_name)
{
    int old_path;
    int v2;
    int old_path_buf[8];
    int new_path_buf[8];

    mc_poll_events_gtmenu(0);
    old_path = (int)mc_format_path_gtmenu((char *)&old_path_buf, (char *)old_name);
    v2 = (int)mc_format_path_gtmenu((char *)&new_path_buf, (char *)new_name);
    rename(old_path, v2);
    *(short *)&g_gtmenu_mc_fsm_state = 7;
    return 7;
}


int mc_read_blocks(int filename, int buf, int start_block, int block_count)
{
    int r = 0;
    int fd = mc_open_file_gtmenu(filename, 0x8001);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_poll_events_gtmenu(0);
        read(fd, buf, block_count << 7);
        r = 6;
    }
    return (g_gtmenu_mc_fsm_state = r);
}

static long mc_read_raw_sector_gtmenu(long block, unsigned char *buf)
{
    unsigned short chan;

    g_gtmenu_mc_fsm_state = 9;
    chan = g_gtmenu_mc_active_channel;
    return _card_read(chan, block, buf);
}


int mc_write_blocks(int filename, int buf, int start_block, int block_count)
{
    int r = 0;
    int fd = mc_open_file_gtmenu(filename, 0x8002);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_poll_events_gtmenu(0);
        write(fd, buf, block_count << 7);
        r = 8;
    }
    return (g_gtmenu_mc_fsm_state = r);
}

static long mc_write_raw_sector_gtmenu(long block, unsigned char *buf)
{
    unsigned short chan;

    g_gtmenu_mc_fsm_state = 10;
    chan = g_gtmenu_mc_active_channel;
    return _card_write(chan, block, buf);
}
