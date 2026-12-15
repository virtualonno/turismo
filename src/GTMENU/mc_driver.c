#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "gtmenu_internal.h"
#include "gt_crt.h"
#include "mc_request.h"

/* The saved state's checksum: a CRC-16 with the CCITT polynomial (seed 0x3770) in
   the low half, an add-and-xor sum of the bytes (seed 0xaaaa) in the high half. */

unsigned int compute_state_checksum(const unsigned char *data, unsigned int size)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < size; i++) {
        unsigned int b = data[i];
        unsigned int bit;

        sum += b;
        sum ^= b << 8;
        for (bit = 0; bit < 8; bit++) {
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

enum {
    MC_POLL_NOWAIT = 0
};

enum {
    MC_FSM_IDLE = 0,
    MC_FSM_INFO = 1,
    MC_FSM_CLEAR = 2,
    MC_FSM_LOAD = 3,
    MC_FSM_ERASE = 4,
    MC_FSM_FORMAT = 5,
    MC_FSM_READ_FILE = 6,
    MC_FSM_RENAME = 7,
    MC_FSM_WRITE_FILE = 8,
    MC_FSM_READ_RAW = 9,
    MC_FSM_WRITE_RAW = 10
};

static unsigned short g_gtmenu_mc_active_channel = 0;
static unsigned short g_gtmenu_mc_fsm_state = 0;
unsigned short g_mc_port_state = 3;

static unsigned short g_gtmenu_mc_loaded_flag = 0;
static short g_gtmenu_mc_last_ev_bits = 0;
int mc_port_to_channel(int port);
void mc_select_port(int slot)
{
    *(short *)&g_gtmenu_mc_active_channel = (short)mc_port_to_channel(slot);
    *(short *)&g_gtmenu_mc_loaded_flag = 0;
}

char *mc_format_path_gtmenu(char *dst, char *name)
{
    int v = g_gtmenu_mc_active_channel;
    crt_sprintf_gtos_alias(dst, "bu%d%d:%s", (v >> 4) & 1, v & 3, name);
    return dst;
}

static int g_gtmenu_mc_open_fd;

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

int mc_decode_event_status(int ev_bits);

static int mc_step_state(void)
{
    int ev;
    int ev16;
    int state;
    int status;

    ev = mc_poll_events_gtmenu(MC_POLL_NOWAIT);
    state = (unsigned short)g_gtmenu_mc_fsm_state;
    ev16 = ev & 0xffff;
    g_gtmenu_mc_last_ev_bits = ev;
    switch (state) {
    case MC_FSM_INFO:
    case MC_FSM_LOAD:
    case MC_FSM_READ_FILE:
    case MC_FSM_WRITE_FILE:
        status = mc_decode_event_status(ev16 & 0xf0);
        break;
    case MC_FSM_CLEAR:
    case MC_FSM_ERASE:
    case MC_FSM_FORMAT:
    case MC_FSM_RENAME:
    case MC_FSM_READ_RAW:
    case MC_FSM_WRITE_RAW:
        status = mc_decode_event_status(ev16 & 0xf);
        break;
    case MC_FSM_IDLE:
        _card_info(g_gtmenu_mc_active_channel);
        state = MC_FSM_INFO;
        /* fallthrough */
    default:
        status = MC_STATUS_BUSY;
        break;
    }
    if (status != MC_STATUS_BUSY && (state == MC_FSM_READ_FILE || state == MC_FSM_WRITE_FILE)) {
        state = mc_close_file();
    }
    switch (status) {
    case MC_STATUS_BUSY:
        break;
    case MC_STATUS_OK:
        if (state != MC_FSM_LOAD) {
            if (g_gtmenu_mc_loaded_flag == 0) {
                _card_load(g_gtmenu_mc_active_channel);
                state = MC_FSM_LOAD;
            } else {
                state = MC_FSM_IDLE;
            }
        } else {
            g_gtmenu_mc_loaded_flag = 1;
            state = MC_FSM_IDLE;
        }
        break;
    case MC_STATUS_NEW_CARD:
        if (state == MC_FSM_INFO) {
            g_gtmenu_mc_loaded_flag = 0;
            _card_clear(g_gtmenu_mc_active_channel);
            state = MC_FSM_CLEAR;
        } else {
            state = MC_FSM_IDLE;
            status = MC_STATUS_UNFORMATTED;
        }
        break;
    case MC_STATUS_NO_CARD:
        state = MC_FSM_IDLE;
        break;
    default:
        state = MC_FSM_IDLE;
        break;
    }
    g_gtmenu_mc_fsm_state = state;
    *(short *)&g_mc_port_state = status;
    return state;
}

static int mc_step_state(void);
int mc_poll_state_gtmenu(void)
{
    int state;
    unsigned int port_state;

    state = mc_step_state();
    port_state = *(unsigned short *)&g_mc_port_state;
    if (state == 3 && port_state == 1) {
        state = mc_step_state();
    }
    return state;
}

extern int g_gtmenu_mc_wait_idle_cb;
int mc_poll_state_gtmenu(void);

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

int mc_start_format(void)
{
    int path;
    int path_buf[8];

    mc_poll_events_gtmenu(MC_POLL_NOWAIT);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, "");
    format(path);
    *(short *)&g_gtmenu_mc_fsm_state = MC_FSM_FORMAT;
    return MC_FSM_FORMAT;
}

static int mc_erase_file(int filename)
{
    int path;
    int path_buf[8];

    mc_poll_events_gtmenu(MC_POLL_NOWAIT);
    path = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    erase(path);
    *(short *)&g_gtmenu_mc_fsm_state = MC_FSM_ERASE;
    return MC_FSM_ERASE;
}

static int mc_rename_file(int old_name, int new_name)
{
    int old_path;
    int new_path;
    int old_path_buf[8];
    int new_path_buf[8];

    mc_poll_events_gtmenu(MC_POLL_NOWAIT);
    old_path = (int)mc_format_path_gtmenu((char *)&old_path_buf, (char *)old_name);
    new_path = (int)mc_format_path_gtmenu((char *)&new_path_buf, (char *)new_name);
    rename(old_path, new_path);
    *(short *)&g_gtmenu_mc_fsm_state = MC_FSM_RENAME;
    return MC_FSM_RENAME;
}

int mc_start_read_blocks(int filename, int buf, int start_block, int block_count)
{
    int r = MC_FSM_IDLE;
    int fd = mc_open_file_gtmenu(filename, 0x8001);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_poll_events_gtmenu(MC_POLL_NOWAIT);
        read(fd, buf, block_count << 7);
        r = MC_FSM_READ_FILE;
    }
    return (g_gtmenu_mc_fsm_state = r);
}

static long mc_read_raw_sector_gtmenu(long block, unsigned char *buf)
{
    unsigned short chan;

    g_gtmenu_mc_fsm_state = MC_FSM_READ_RAW;
    chan = g_gtmenu_mc_active_channel;
    return _card_read(chan, block, buf);
}

int mc_start_write_blocks(int filename, int buf, int start_block, int block_count)
{
    int r = MC_FSM_IDLE;
    int fd = mc_open_file_gtmenu(filename, 0x8002);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_poll_events_gtmenu(MC_POLL_NOWAIT);
        write(fd, buf, block_count << 7);
        r = MC_FSM_WRITE_FILE;
    }
    return (g_gtmenu_mc_fsm_state = r);
}

static long mc_write_raw_sector_gtmenu(long block, unsigned char *buf)
{
    unsigned short chan;

    g_gtmenu_mc_fsm_state = MC_FSM_WRITE_RAW;
    chan = g_gtmenu_mc_active_channel;
    return _card_write(chan, block, buf);
}
