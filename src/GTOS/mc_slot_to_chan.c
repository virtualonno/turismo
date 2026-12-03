#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"

int mc_port_to_channel(int port) __asm__("mc_slot_to_chan");
#include "common_mc_port_to_channel.inl"

extern unsigned short g_gtos_mc_event_mask;

enum {
    MC_EV_CONSUME_POLL = 0,
    MC_EV_CONSUME_WAIT_ANY = 1,
    MC_EV_CONSUME_WAIT_SW = 2,
    MC_EV_CONSUME_WAIT_HW = 3
};

int mc_event_consume(int mode)
{
    int result;

    for (;;) {
        EnterCriticalSection();
        result = g_gtos_mc_event_mask;
        g_gtos_mc_event_mask = 0;
        ExitCriticalSection();

        switch (mode) {
        case MC_EV_CONSUME_WAIT_ANY:
            break;
        case MC_EV_CONSUME_WAIT_SW:
            result &= 0xf;
            break;
        case MC_EV_CONSUME_WAIT_HW:
            result &= 0xf0;
            break;
        default:
            goto done;
        }
        if (result)
            break;
    }
done:
    return result;
}

int mc_decode_event_status(int ev_bits) __asm__("mc_event_decode");
#include "common_mc_decode_event_status.inl"

/* Memory card: creates a file of the given number of blocks; 1 on success. */

int mc_io_create_file(int name, int blocks)
{
    int ok;

    if (mc_open_file_gtos(name, blocks << 0x10 | 0x200) != -1) {
        mc_close_file();
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}
