/* The CD and XA driver data block, the XA song-name table and the lookup of a song's track. */
#include "gt_config.h"
#include "gtmain_internal.h"
#include "xa_song_track.h"

#if GT_LOCALE_WEST
#define XA_DATA_GAMEFONT_PAGE \
    "\t.globl\tg_gtmain_gamefont_loaded_page\ng_gtmain_gamefont_loaded_page:\n" \
    "\t.word\t0x000000ff\n"
#define XA_DATA_FONT_GLYPH_WIDTH \
    "\t.globl\tg_gtmain_font_glyph_width\ng_gtmain_font_glyph_width:\n"
#else
#define XA_DATA_GAMEFONT_PAGE ""
#define XA_DATA_FONT_GLYPH_WIDTH ""
#endif

asm("\t.data\n"
    XA_DATA_GAMEFONT_PAGE
    "\t.globl\tk_gtmain_view_identity_matrix\nk_gtmain_view_identity_matrix:\n"
    "\t.globl\tidentity_matrix\nidentity_matrix:\n"
    "\t.word\t0x00001000, 0x00000000, 0x00001000, 0x00000000, 0x00001000\n"
    "\t.globl\tg_gtmain_xa_base_lba\ng_gtmain_xa_base_lba:\n"
    "\t.globl\tg_gtmain_xa_base_lba_us\ng_gtmain_xa_base_lba_us:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_track_start_lba\ng_gtmain_xa_track_start_lba:\n"
    "\t.globl\tg_gtmain_xa_track_start_lba_us\ng_gtmain_xa_track_start_lba_us:\n"
    "\t.globl\tg_gtmain_xa_track_start_lba_eu\ng_gtmain_xa_track_start_lba_eu:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_track_byte_size\ng_gtmain_xa_track_byte_size:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_sector_callback\ng_gtmain_xa_sector_callback:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\txa_repeat\nxa_repeat:\n"
    XA_DATA_FONT_GLYPH_WIDTH
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_filter_file\ng_gtmain_xa_filter_file:\n"
    "\t.byte\t1\n"
    "\t.globl\tg_gtmain_xa_filter_channel\ng_gtmain_xa_filter_channel:\n"
    "\t.byte\t0, 0, 0\n"
    "\t.globl\tg_gtmain_spu_cd_volume\ng_gtmain_spu_cd_volume:\n"
    "\t.globl\tg_gtmain_spu_cd_volume_us\ng_gtmain_spu_cd_volume_us:\n"
    "\t.half\t0x7fff\n"
    "\t.globl\tcd_last_intr\ncd_last_intr:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_xa_pending_request\ng_gtmain_xa_pending_request:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_cd_lz_abort\ng_cd_lz_abort:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_cd_status_code\ng_gtmain_cd_status_code:\n"
    "\t.globl\tg_gtmain_cd_status_code_us\ng_gtmain_cd_status_code_us:\n"
    "\t.byte\t4\n"
    "\t.globl\tg_gtmain_cd_active_cmd_state\ng_gtmain_cd_active_cmd_state:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_cd_toc_init_state\ng_gtmain_cd_toc_init_state:\n"
    "\t.byte\t1\n"
    "\t.globl\tg_gtmain_cd_disc_type\ng_gtmain_cd_disc_type:\n"
    "\t.word\t0\n"
    "\t.globl\tcd_mode\ncd_mode:\n"
    "\t.word\t0\n"
    "\t.text\n");
char *xa_song_names[26] = {
#include "xa_track_names.inc"
};

short k_gtmain_z_flip_matrix[10] = { 4096, 0, 0, 0, 4096, 0, 0, 0, -4096, 0 };
#if GT_LOCALE_WEST
int g_sfx_master_volume = 0x4000;
#endif

int xa_song_track(int song)
{
    return xa_find_track(xa_song_names[song]);
}
