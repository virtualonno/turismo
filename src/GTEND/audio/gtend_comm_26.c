/* Common storage block 26: XA audio end sector and CD mode flags. */

int g_gtend_xa_end_lba;
unsigned char g_gtend_xa_cd_mode;

/* Common storage block 27: ISO 9660 directory sector scratch buffer. */

unsigned char g_gtend_iso_dir_sector_buf[0x800];
