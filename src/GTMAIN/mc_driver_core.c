#include "gt_config.h"
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "gt_crt.h"
#include "mc_status.h"
#include "gtmain_internal.h"
#include "mc_decode_event_status.h"
#include "mc_driver_core.h"
#include "mc_port_to_channel.h"

/* The checksum stored with saved game data, replays and the sound state: a
   CRC-16 (polynomial 0x1021) of the bytes in the low half and an add-and-XOR
   sum of them in the high half. */

unsigned int calc_edc(unsigned char *data, unsigned int size)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < size; i++) {
        unsigned int b = data[i];
        unsigned int j;

        sum += b;
        sum ^= b << 8;
        for (j = 0; j < 8; j++) {
            crc <<= 1;
            if (crc & 0x10000) {
                crc ^= 0x11021;
            }
            crc |= (b >> 7) & 1;
            b <<= 1;
        }
    }
    return (crc & 0xffff) | (sum << 16);
}

KeyRepeat g_key_repeat_default = { 30, 10, 0 };
#if GT_LOCALE_EU
asm("\t.globl\tg_gtmain_eu_key_repeat_rate\n"
    "g_gtmain_eu_key_repeat_rate = g_key_repeat_default + 1\n");
#endif
static unsigned short g_gtmain_mc_selected_port = 0;
static unsigned short g_gtmain_mc_state_machine = 0;
unsigned short g_gtmain_mc_last_status = 3;
static unsigned short g_gtmain_mc_card_loaded_flag = 0;
static unsigned short g_gtmain_mc_last_raw_events = 0;
static unsigned short g_gtmain_mc_state_pad_u16 = 0;
unsigned short k_gtmain_dualshock_act_align_0 = 0x0100;
static unsigned short k_gtmain_dualshock_act_align_1 = 0xffff;
static unsigned short k_gtmain_dualshock_act_align_2 = 0xffff;
static unsigned short k_gtmain_dualshock_act_align_pad = 0;
extern int g_gtmain_mc_open_fd;


void mc_select_port(int port)
{
    *(short *)&g_gtmain_mc_selected_port = (short)mc_port_to_channel(port);
    *(short *)&g_gtmain_mc_card_loaded_flag = 0;
}

static const char s_bu_fmt[16] = "bu%d%d:%s";

char *mc_format_path_gtmenu(char *dst, char *name)
{
    int v = g_gtmain_mc_selected_port;
    crt_sprintf_gtos_alias(dst, (char *)s_bu_fmt, (v >> 4) & 1, v & 3, name);
    return dst;
}

int mc_open_file_gtmenu(int filename, int open_flags)
{
    int fd;
    int path_buf[8];

    mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    fd = open((int)&path_buf, open_flags);
    g_gtmain_mc_open_fd = fd;
    return fd;
}

int mc_close_file(void)
{
    close(g_gtmain_mc_open_fd);
    return 0;
}

enum {
    MC_EVENTS_POLL = 0
};

enum {
    MC_STATE_IDLE = 0,
    MC_STATE_CARD_INFO = 1,
    MC_STATE_CARD_CLEAR = 2,
    MC_STATE_CARD_LOAD = 3,
    MC_STATE_ERASE = 4,
    MC_STATE_FORMAT = 5,
    MC_STATE_FILE_READ = 6,
    MC_STATE_RENAME = 7,
    MC_STATE_FILE_WRITE = 8,
    MC_STATE_SECTOR_READ = 9,
    MC_STATE_SECTOR_WRITE = 10
};

enum {
    MC_STATUS_TIMEOUT = 3,
    MC_STATUS_NEW_CARD_ABORT = 5
};

static int mc_poll_state_gtmain(void)
{
    int raw_events;
    int state;
    int events;
    int status;

    raw_events = mc_read_event_flags(MC_EVENTS_POLL);
    state = g_gtmain_mc_state_machine;
    events = raw_events & 0xffff;
    g_gtmain_mc_last_raw_events = raw_events;
    switch (state) {
    case MC_STATE_CARD_INFO:
    case MC_STATE_CARD_LOAD:
    case MC_STATE_FILE_READ:
    case MC_STATE_FILE_WRITE:
        status = mc_decode_event_status(events & 0xf0);
        break;
    case MC_STATE_CARD_CLEAR:
    case MC_STATE_ERASE:
    case MC_STATE_FORMAT:
    case MC_STATE_RENAME:
    case MC_STATE_SECTOR_READ:
    case MC_STATE_SECTOR_WRITE:
        status = mc_decode_event_status(events & 0xf);
        break;
    case MC_STATE_IDLE:
        _card_info(g_gtmain_mc_selected_port);
        state = MC_STATE_CARD_INFO;
        /* fallthrough */
    default:
        status = MC_STATUS_BUSY;
        break;
    }
    if (status != MC_STATUS_BUSY) {
        if (state == MC_STATE_FILE_READ || state == MC_STATE_FILE_WRITE) {
            state = mc_close_file();
        }
    }
    switch (status) {
    case MC_STATUS_BUSY:
        break;
    case MC_STATUS_OK:
        if (state != MC_STATE_CARD_LOAD) {
            if (g_gtmain_mc_card_loaded_flag == 0) {
                _card_load(g_gtmain_mc_selected_port);
                state = MC_STATE_CARD_LOAD;
            } else {
                state = MC_STATE_IDLE;
            }
        } else {
            g_gtmain_mc_card_loaded_flag = 1;
            state = MC_STATE_IDLE;
        }
        break;
    case MC_STATUS_NEW_CARD:
        if (state == MC_STATE_CARD_INFO) {
            g_gtmain_mc_card_loaded_flag = 0;
            _card_clear(g_gtmain_mc_selected_port);
            state = MC_STATE_CARD_CLEAR;
        } else {
            state = MC_STATE_IDLE;
            status = MC_STATUS_NEW_CARD_ABORT;
        }
        break;
    case MC_STATUS_TIMEOUT:
    default:
        state = MC_STATE_IDLE;
        break;
    }
    g_gtmain_mc_state_machine = state;
    g_gtmain_mc_last_status = status;
    return state;
}

int mc_step(void)
{
    int state;
    unsigned int last_status;

    state = mc_poll_state_gtmain();
    last_status = *(unsigned short *)&g_gtmain_mc_last_status;
    if (state == MC_STATE_CARD_LOAD && last_status == MC_STATUS_OK) {
        state = mc_poll_state_gtmain();
    }
    return state;
}

int mc_wait(void)
{
    int cb;

    for (;;) {
        if (mc_step() != 0) {
            cb = g_gtmain_mc_done_callback;
            if (cb != 0) {
                ((int (*)())cb)();
            }
            VSync(0);
            continue;
        }
        break;
    }
    return *(unsigned short *)&g_gtmain_mc_last_status;
}

int mc_start_format(void)
{
    int path;
    int path_buf[8];

    mc_read_event_flags(MC_EVENTS_POLL);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)k_gtmain_mc_format_path_seed);
    format(path);
    *(short *)&g_gtmain_mc_state_machine = MC_STATE_FORMAT;
    return MC_STATE_FORMAT;
}

int mc_start_erase(int filename)
{
    int path;
    int path_buf[8];

    mc_read_event_flags(MC_EVENTS_POLL);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    erase(path);
    *(short *)&g_gtmain_mc_state_machine = MC_STATE_ERASE;
    return MC_STATE_ERASE;
}

static int mc_start_rename(int old_name, int new_name)
{
    int old_path;
    int new_path;
    int old_path_buf[8];
    int new_path_buf[8];

    mc_read_event_flags(MC_EVENTS_POLL);
    old_path = (int)mc_format_path_gtmenu((char *)&old_path_buf, (char *)old_name);
    new_path = (int)mc_format_path_gtmenu((char *)&new_path_buf, (char *)new_name);
    rename(old_path, new_path);
    *(short *)&g_gtmain_mc_state_machine = MC_STATE_RENAME;
    return MC_STATE_RENAME;
}

int mc_start_read(int filename, int buf, int sector_offset, int sector_count)
{
    int r = MC_STATE_IDLE;
    int fd = mc_open_file_gtmenu(filename, 0x8001);
    if (fd != -1) {
        if (sector_offset != 0) {
            lseek(fd, sector_offset << 7, 0);
        }
        mc_read_event_flags(MC_EVENTS_POLL);
        read(fd, buf, sector_count << 7);
        r = MC_STATE_FILE_READ;
    }
    return (g_gtmain_mc_state_machine = r);
}

int mc_start_read_sector(long block, unsigned char *buf)
{
    g_gtmain_mc_state_machine = MC_STATE_SECTOR_READ;
    return _card_read(g_gtmain_mc_selected_port, block, buf);
}

int mc_start_write(int filename, int buf, int sector_offset, int sector_count)
{
    int r = MC_STATE_IDLE;
    int fd = mc_open_file_gtmenu(filename, 0x8002);
    if (fd != -1) {
        if (sector_offset != 0) {
            lseek(fd, sector_offset << 7, 0);
        }
        mc_read_event_flags(MC_EVENTS_POLL);
        write(fd, buf, sector_count << 7);
        r = MC_STATE_FILE_WRITE;
    }
    return (g_gtmain_mc_state_machine = r);
}

int mc_start_write_sector(long block, unsigned char *buf)
{
    g_gtmain_mc_state_machine = MC_STATE_SECTOR_WRITE;
    return _card_write(g_gtmain_mc_selected_port, block, buf);
}

/* File-search glob seed and CRT I/O buffer size constants. */

const int k_gtmain_mc_format_path_seed[2] = { 0, 42 };
asm("\t.globl file_search_glob\nfile_search_glob = k_gtmain_mc_format_path_seed + 4\n");
const int _crt_buf_size = 0x4000;
