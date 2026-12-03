#include "gtmain_internal.h"
#include "inst_bank.h"

extern char g_gtmain_common_inst_bank_hdr[];

void load_race_sfx_bank(int bank_index)
{
    gtmain_load_inst_bank((int)g_gtmain_common_inst_bank_hdr, 0x1010, (int)g_gtmain_race_prim_pool_0, 0x500, bank_index);
}

/* Loads the sound archive's instrument bank 2, its samples at SPU address 0x2c800. */


static void load_extra_inst_bank(struct InstBank *bank, int buf, int buf_size)
{
    gtmain_load_inst_bank(bank, 0x2c800, buf, buf_size, 2);
}
