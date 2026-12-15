/* Loads entry 12 + language of messages.dat into g_gtmenu_eu_loc_str_buf. */
#include "gt_config.h"
#if GT_LOCALE_WEST
#include "archive_io.h"
extern int g_gtmenu_lang_unit_mode;
extern char g_gtmenu_eu_loc_str_buf[];
void *archive_read_header(char *path, int *lba, void *buf, unsigned int size);
void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size);

void load_notices_dat(void)
{
    char *path;
    unsigned char lang;
    void *header;
    int buf[512];
    int lba;

    path = "messages.dat";
    lang = *(unsigned char *)&g_gtmenu_lang_unit_mode;
    header = archive_read_header(path, &lba, buf, 0x800);
    archive_read_entry(path, header, lba, lang + 12, g_gtmenu_eu_loc_str_buf, 0);
}
#endif
