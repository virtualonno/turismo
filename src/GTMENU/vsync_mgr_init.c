#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "gt_crt.h"
#include "pad_mgr.h"
#include "gtmenu_internal.h"
#include <libgte.h>
#include <libgpu.h>

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_hw_init(void)
{
    crt_memset((int)g_gtmenu_pad_poll_state, 0, 0x60);
    PadInitDirect(((PadDmaBuffers *)g_gtmenu_pad_dma_buf)->port[0], ((PadDmaBuffers *)g_gtmenu_pad_dma_buf)->port[1]);
    PadStartCom();
}

int g_gtmenu_vsync_list_head = 0;
int g_gtmenu_vsync_installed = 0;
void vsync_cb_dispatch(void);

int vsync_mgr_init(int mode)
{
    if (g_gtmenu_vsync_installed != 0) {
        return -1;
    }
    g_gtmenu_vsync_installed = 1;
    g_gtmenu_vsync_session_frames = 0;
    g_gtmenu_vsync_tick_counter = 0;
    ResetGraph(mode);
    g_gtmenu_vsync_list_head = 0;
    VSyncCallback(vsync_cb_dispatch);
    return 0;
}

unsigned short g_gtmenu_mc_event_bits = 0;

void mc_event_set_flag(unsigned short flag)
{
    g_gtmenu_mc_event_bits |= flag;
}

void mc_event_set_flag(unsigned short flag);
void mc_sw_ioe_cb(void)
{
    mc_event_set_flag(1);
}

void mc_sw_error_cb(void)
{
    mc_event_set_flag(2);
}

void mc_sw_timeout_cb(void)
{
    mc_event_set_flag(4);
}

void mc_sw_new_cb(void)
{
    mc_event_set_flag(8);
}

void mc_hw_ioe_cb(void)
{
    mc_event_set_flag(0x10);
}

void mc_hw_error_cb(void)
{
    mc_event_set_flag(0x20);
}

void mc_hw_timeout_cb(void)
{
    mc_event_set_flag(0x40);
}

void mc_hw_new_cb(void)
{
    mc_event_set_flag(0x80);
}

struct McBiosEventDesc {
    int a;
    int b;
    void (*c)(void);
};
static struct McBiosEventDesc k_gtmenu_mc_event_descs[8] = {
    { -268435439, 4, mc_sw_ioe_cb },
    { -268435439, 32768, mc_sw_error_cb },
    { -268435439, 256, mc_sw_timeout_cb },
    { -268435439, 8192, mc_sw_new_cb },
    { -201326591, 4, mc_hw_ioe_cb },
    { -201326591, 32768, mc_hw_error_cb },
    { -201326591, 256, mc_hw_timeout_cb },
    { -201326591, 8192, mc_hw_new_cb },
};

void mc_events_open(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_gtmenu_mc_bios_events[i] = open_and_enable_event(k_gtmenu_mc_event_descs[i].a, k_gtmenu_mc_event_descs[i].b, 4096, (int)k_gtmenu_mc_event_descs[i].c);
    }
}

void mc_events_close(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmenu_mc_bios_events[i]);
    }
    ExitCriticalSection();
}
