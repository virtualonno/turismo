#include "gt_config.h"
#include <sys/types.h>
#include <libcd.h>
#include <libetc.h>
#include "cd/cd_decls.h"
#include "../gtos_internal.h"

#if GT_LOCALE_JP
short cd_audio_volume = 0x7fff;
unsigned char cd_last_intr = 0;
unsigned char g_gtos_cd_subrequest_state = 0;
unsigned char g_cd_lz_abort = 0;
unsigned char g_gtos_cd_drive_ready_state = 4;
unsigned char cd_pending_cmd = 0;
unsigned char disc_check_state = 1;
unsigned char disc_check_result = 0;
unsigned char cd_mode[4] = { 0 };
#else
#endif
unsigned char disc_check_track[4] = { 0 };
unsigned char disc_check_mode[4] = { 0 };
CdlLOC disc_check_loc = { 0, 2, 0, 0 };

void cd_set_mode(unsigned char mode)
{
    unsigned char old = cd_mode[0];

    cd_mode[0] = mode;
    if ((old ^ mode) & 0x80) {
        CdControl(0xe, cd_mode, 0);
        VSync(0);
        VSync(3);
    }
}
