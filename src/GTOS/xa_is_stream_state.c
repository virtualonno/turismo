#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"

enum {
    GTOS_XA_START_IDLE = 0,
    GTOS_XA_START_CHECK_END = 15,
    GTOS_XA_START_STREAMING = 16
};

enum {
    GTOS_XA_START_REQ_NONE = 0,
    GTOS_XA_START_REQ_RESTART = 1
};

int xa_can_start(int state) __asm__("xa_is_stream_state");
#include "common_xa_can_start.inl"

int disc_check_step(void);
int xa_get_status(int);
void xa_install_callbacks_jp(void);
int xa_apply_filter(void);
int xa_is_stream_state(int);

#if defined(VERSION_US)
void xa_install_callbacks_us(void);
#elif defined(VERSION_EU)
void xa_install_callbacks_eu(void);
#else
#endif

void cd_stream_restart(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    k_gtmain_footer_choice_right_rect = k_gtmain_footer_backdrop_rect;
    if (xa_is_stream_state(state) != 0) {
        int req;
        if (state == 0) {
#if defined(VERSION_US)
            xa_install_callbacks_us();
#elif defined(VERSION_EU)
            xa_install_callbacks_eu();
#else
            xa_install_callbacks_jp();
#endif
            xa_apply_filter();
            req = 0;
        } else {
            xa_get_status(1);
            req = 1;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}


#if defined(VERSION_US)
void xa_install_callbacks_us(void);
#elif defined(VERSION_EU)
void xa_install_callbacks_eu(void);
#endif

void xa_stream_start(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    if (xa_is_stream_state(state) != 0) {
        int req;
        switch (state) {
        case GTOS_XA_START_CHECK_END:
        case GTOS_XA_START_STREAMING:
            req = GTOS_XA_START_REQ_NONE;
            break;
        case GTOS_XA_START_IDLE:
#if defined(VERSION_US)
            xa_install_callbacks_us();
#elif defined(VERSION_EU)
            xa_install_callbacks_eu();
#else
            xa_install_callbacks_jp();
#endif
            xa_apply_filter();
            req = GTOS_XA_START_REQ_NONE;
            break;
        default:
            xa_get_status(1);
            req = GTOS_XA_START_REQ_RESTART;
            break;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}
