#include "gt_config.h"
#include "psx_hw.h"
#if GT_LOCALE_WEST
short cd_audio_volume = 0x7fff;
unsigned char cd_last_intr = 0;
unsigned char g_gtos_cd_subrequest_state = 0;
unsigned char g_cd_lz_abort = 0;
unsigned char g_gtos_cd_drive_ready_state = 4;
unsigned char cd_pending_cmd = 0;
unsigned char disc_check_state = 1;
unsigned char disc_check_result = 0;
static unsigned char s_disc_check_align_unused_a = 0;
static unsigned char s_disc_check_align_unused_b = 0;
static unsigned char s_disc_check_align_unused_c = 0;
unsigned char cd_mode[4] = { 0 };
static unsigned char s_stream_dat_base_lba_storage[4] = { 0 };
#else
extern short cd_audio_volume;
#endif

void spu_set_cd_volume(int shift)
{
    short *spu;
    int v;

    v = cd_audio_volume;
    /* kept: under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns). */
    do {
        spu = (short *)SPU_REG_BASE;
    } while (0);
    v >>= shift;
    spu[SPU_REG_CDVOL_L] = v;
    spu[SPU_REG_CDVOL_R] = v;
}

#if GT_LOCALE_WEST
asm("\t.globl\tg_gtos_cd_last_intr_alias\n"
    "g_gtos_cd_last_intr_alias = cd_last_intr\n"
    "\t.globl\tg_gtos_stream_dat_base_lba\n"
    "g_gtos_stream_dat_base_lba = cd_mode + 4\n");
#endif
