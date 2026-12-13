/* MDEC VLC Huffman table continuation (704 words) and default CD sector callback. */

int cd_read_default_sector_cb(void);

/* MDEC VLC Huffman lookup table (704 words, indexed from lz = 1 via -0x100 bias). */
unsigned int k_gtend_mdec_vlc_table[704] = {
#include "mdec_vlc_table.inc"
};

int (*g_gtend_cd_sector_callback)(void) = cd_read_default_sector_cb;
