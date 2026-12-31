/* The CD and XA driver data block, the XA song-name table and the lookup of a song's track. */
#include "gt_config.h"
#include "../gtmain_internal.h"
#include "audio/audio_decls.h"

short g_gtmain_spu_cd_volume = 0x7fff;
unsigned char cd_last_intr = 0;
unsigned char g_gtmain_xa_pending_request = 0;
unsigned char g_cd_lz_abort = 0;
unsigned char g_gtmain_cd_status_code = 4;
unsigned char g_gtmain_cd_active_cmd_state = 0;
unsigned char g_gtmain_cd_toc_init_state = 1;
unsigned char g_gtmain_cd_disc_type = 0;
unsigned char cd_mode[4] = { 0, 0, 0, 0 };
#define XA_TRACK_NAMES_TABLE xa_song_names
#include "audio/xa_track_names.inc"
#undef XA_TRACK_NAMES_TABLE

short k_gtmain_z_flip_matrix[10] = { 4096, 0, 0, 0, 4096, 0, 0, 0, -4096, 0 };
#if GT_LOCALE_WEST
int g_sfx_master_volume = 0x4000;
#endif

int xa_song_track(int song)
{
    return xa_find_track(xa_song_names[song]);
}
