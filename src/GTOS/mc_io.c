#include "gt_config.h"
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "gt_crt.h"
#include "gtos_internal.h"

unsigned int calc_edc(const unsigned char *buf, unsigned int len)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < len; i++) {
        unsigned int b = buf[i];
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

static unsigned short g_gtos_mc_active_port = 0;
unsigned short g_gtos_mc_poll_state = 0;
unsigned short g_mc_port_state = 3;
static unsigned short g_gtos_mc_dir_loaded = 0;
static unsigned short g_gtos_mc_last_events = 0;
int mc_port_to_channel(int port);

void mc_select_port(int slot)
{
    *(short *)&g_gtos_mc_active_port = (short)mc_port_to_channel(slot);
    *(short *)&g_gtos_mc_dir_loaded = 0;
}

char *mc_format_path_gtos(char *dst, char *name)
{
    int v = g_gtos_mc_active_port;
    crt_sprintf_gtos_alias(dst, "bu%d%d:%s", (v >> 4) & 1, v & 3, name);
    return dst;
}

static int g_gtos_mc_open_fd;

int mc_open_file_gtos(int filename, int flags)
{
    int fd;
    int file_path[8];

    mc_format_path_gtos((int)&file_path, filename);
    fd = open((int)&file_path, flags);
    g_gtos_mc_open_fd = fd;
    return fd;
}

int mc_close_file(void)
{
    close(g_gtos_mc_open_fd);
    return 0;
}

enum {
    MC_IO_EV_POLL = 0
};

enum {
    MC_IO_IDLE = 0,
    MC_IO_CARD_INFO = 1,
    MC_IO_CARD_CLEAR = 2,
    MC_IO_CARD_LOAD = 3,
    MC_IO_ERASE = 4,
    MC_IO_FORMAT = 5,
    MC_IO_READ = 6,
    MC_IO_RENAME = 7,
    MC_IO_WRITE = 8,
    MC_IO_RAW_READ = 9,
    MC_IO_RAW_WRITE = 10
};

enum {
    MC_IO_STAT_BUSY = 0,
    MC_IO_STAT_OK = 1,
    MC_IO_STAT_ERROR = 2,
    MC_IO_STAT_NO_CARD = 3,
    MC_IO_STAT_NEW_CARD = 4,
    MC_IO_STAT_UNFORMATTED = 5
};

int mc_decode_event_status(int ev_bits);

static int mc_io_step_inner(void)
{
    int raw_events;
    int state;
    int events;
    int status;

    raw_events = mc_event_consume(MC_IO_EV_POLL);
    state = g_gtos_mc_poll_state;
    events = raw_events & 0xffff;
    g_gtos_mc_last_events = raw_events;
    switch (state) {
    case MC_IO_CARD_INFO:
    case MC_IO_CARD_LOAD:
    case MC_IO_READ:
    case MC_IO_WRITE:
        status = mc_decode_event_status(events & 0xf0);
        break;
    case MC_IO_CARD_CLEAR:
    case MC_IO_ERASE:
    case MC_IO_FORMAT:
    case MC_IO_RENAME:
    case MC_IO_RAW_READ:
    case MC_IO_RAW_WRITE:
        status = mc_decode_event_status(events & 0xf);
        break;
    case MC_IO_IDLE:
        _card_info(g_gtos_mc_active_port);
        state = MC_IO_CARD_INFO;
        /* fallthrough */
    default:
        status = MC_IO_STAT_BUSY;
        break;
    }
    if (status != MC_IO_STAT_BUSY) {
        if (state == MC_IO_READ || state == MC_IO_WRITE) {
            state = mc_close_file();
        }
    }
    switch (status) {
    case MC_IO_STAT_BUSY:
        break;
    case MC_IO_STAT_OK:
        if (state != MC_IO_CARD_LOAD) {
            if (g_gtos_mc_dir_loaded == 0) {
                _card_load(g_gtos_mc_active_port);
                state = MC_IO_CARD_LOAD;
            } else {
                state = MC_IO_IDLE;
            }
        } else {
            g_gtos_mc_dir_loaded = 1;
            state = MC_IO_IDLE;
        }
        break;
    case MC_IO_STAT_NEW_CARD:
        if (state == MC_IO_CARD_INFO) {
            g_gtos_mc_dir_loaded = 0;
            _card_clear(g_gtos_mc_active_port);
            state = MC_IO_CARD_CLEAR;
        } else {
            state = MC_IO_IDLE;
            status = MC_IO_STAT_UNFORMATTED;
        }
        break;
    case MC_IO_STAT_NO_CARD:
    default:
        state = MC_IO_IDLE;
        break;
    }
    g_gtos_mc_poll_state = state;
    g_mc_port_state = status;
    return state;
}

static int mc_io_step_inner(void);

int mc_step(void)
{
    int state;
    unsigned int port_state;

    state = mc_io_step_inner();
    port_state = *(unsigned short *)&g_mc_port_state;
    if (state == 3 && port_state == 1) {
        state = mc_io_step_inner();
    }
    return state;
}

int mc_wait(void)
{
    int busy_cb;

    for (;;) {
        if (mc_step() != 0) {
            busy_cb = g_gtos_mc_busy_vsync_cb;
            if (busy_cb != 0) {
                ((int (*)())busy_cb)();
            }
            VSync(0);
            continue;
        }
        break;
    }
    return *(unsigned short *)&g_mc_port_state;
}

static const char k_gtos_mc_format_empty_name[] = "";

int mc_start_format(void)
{
    int path;
    int dev_path[8];

    mc_event_consume(MC_IO_EV_POLL);
    path = mc_format_path_gtos((int)&dev_path, (int)k_gtos_mc_format_empty_name);
    format(path);
    *(short *)&g_gtos_mc_poll_state = 5;
    return 5;
}

int mc_io_erase_start(int filename)
{
    int path;
    int file_path[8];

    mc_event_consume(MC_IO_EV_POLL);
    path = mc_format_path_gtos((int)&file_path, filename);
    erase(path);
    *(short *)&g_gtos_mc_poll_state = 4;
    return 4;
}

static int mc_io_rename_start(int old_name, int new_name)
{
    int old_path_str;
    int new_path_str;
    int old_path[8];
    int new_path[8];

    mc_event_consume(MC_IO_EV_POLL);
    old_path_str = mc_format_path_gtos((int)&old_path, old_name);
    new_path_str = mc_format_path_gtos((int)&new_path, new_name);
    rename(old_path_str, new_path_str);
    *(short *)&g_gtos_mc_poll_state = 7;
    return 7;
}

int mc_io_read_start(int filename, int buf, int start_block, int block_count)
{
    int r = 0;
    int fd = mc_open_file_gtos(filename, 0x8001);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_event_consume(MC_IO_EV_POLL);
        read(fd, buf, block_count << 7);
        r = 6;
    }
    return (g_gtos_mc_poll_state = r);
}

int mc_io_raw_read_start(long block, unsigned char *buf)
{
    g_gtos_mc_poll_state = 9;
    return _card_read(g_gtos_mc_active_port, block, buf);
}

extern unsigned short g_gtos_mc_poll_state;

int mc_io_write_start(int filename, int buf, int start_block, int block_count)
{
    int r = 0;
    int fd = mc_open_file_gtos(filename, 0x8002);
    if (fd != -1) {
        if (start_block != 0) {
            lseek(fd, start_block << 7, 0);
        }
        mc_event_consume(MC_IO_EV_POLL);
        write(fd, buf, block_count << 7);
        r = 8;
    }
    return (g_gtos_mc_poll_state = r);
}

int mc_io_raw_write_start(long block, unsigned char *buf)
{
    g_gtos_mc_poll_state = 10;
    return _card_write(g_gtos_mc_active_port, block, buf);
}

#if GT_LOCALE_WEST

#endif
