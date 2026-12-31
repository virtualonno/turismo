/* MDEC VLC Huffman table continuation (704 words) and default CD sector callback. */

int cd_read_default_sector_cb(void);

/* MDEC VLC Huffman lookup table (704 words, indexed from lz = 1 via -0x100 bias). */
#define MDEC_VLC_TABLE k_gtend_mdec_vlc_table
#include "movie/mdec_vlc_table.inc"
#undef MDEC_VLC_TABLE

int (*g_gtend_cd_sector_callback)(void) = cd_read_default_sector_cb;
