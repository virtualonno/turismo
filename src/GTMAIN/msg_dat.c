#include "archive_io.h"

extern char g_gtmain_loc_string_block[];
extern char g_gtmain_eu_hud_locale_text_bank[];
extern int g_gtmain_eu_language_index;
extern char g_gtmain_eu_session_settings[];
extern char g_gtmain_eu_license_desc_table[];

void load_msg_dat(void)
{
    char *name;
    unsigned int entry;
    ArchiveHeader *header;
    int header_buf[512];
    int base_sector;

    name = "messages.dat";
    entry = *(unsigned char *)&g_gtmain_eu_language_index;
    header = (ArchiveHeader *)archive_read_header(name, &base_sector, header_buf, 0x800);
    archive_read_entry(name, header, base_sector, entry, g_gtmain_eu_hud_locale_text_bank, 0);
    archive_read_entry(name, header, base_sector, entry + 6, g_gtmain_loc_string_block, 0);
    if (*(unsigned short *)(void *)g_gtmain_eu_session_settings == 0x402) {
        archive_read_entry(name, header, base_sector, entry + 0x12, g_gtmain_eu_license_desc_table, 0);
    }
}
