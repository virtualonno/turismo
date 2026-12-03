#if defined(VERSION_US) || defined(VERSION_EU)
short cd_audio_volume = 0x7fff;
unsigned char cd_last_intr = 0;
unsigned char g_gtos_cd_subrequest_state = 0;
unsigned char g_gtos_cd_read_error_flag = 0;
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
    int v = cd_audio_volume >> shift;
    __asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));
    spu[216] = v;
    spu[217] = v;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_cd_last_intr_alias\ng_gtos_cd_last_intr_alias = cd_last_intr\n"
    "\t.globl\tg_gtos_cd_ready_done_flag_us\ng_gtos_cd_ready_done_flag_us = g_gtos_cd_read_error_flag\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_cd_ready_done_flag_eu\ng_gtos_cd_ready_done_flag_eu = g_gtos_cd_read_error_flag\n"
#endif
    "\t.globl\tg_gtos_stream_dat_base_lba\ng_gtos_stream_dat_base_lba = cd_mode + 4\n"
);
#endif
