/* Set the sequencer and sound-effect volumes from the saved 0-255 volume options. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern int bgm_volume;
extern int se_volume;
extern int option_bgm_volume;
extern int option_se_volume;
void seq_set_master_volume(unsigned short vol);

int sound_apply_volume_options(void)
{
    unsigned char bgm_vol;
    unsigned char v4;
    int v5;
    int v6;

    bgm_vol = *(unsigned char *)&option_bgm_volume;
    seq_set_master_volume(((bgm_vol << 0xe) - bgm_vol) / 0xff & 0xffff);
    v4 = *(unsigned char *)&option_se_volume;
    v5 = (v4 << 0xe) - v4;
    *(short *)&bgm_volume = 0x3fff;
    *(short *)&se_volume = (short)(((v4 << 0xe) - v4) / 0xff);
    v6 = v5 >> 0x1f;
    return v6;
}
#endif

/* Start the sound driver and sequencer, then apply the saved volume options. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern int bgm_current;
int sound_apply_volume_options();
void gtmenu_sound_clear();
void sound_set_rate(int rate);
void seq_set_rate(int rate);
void seq_driver_init();
int spu_set_reverb_mode(int mode, ...);
void spu_set_reverb_enable(int on);
void spu_set_reverb_volume(int l, int r);

void gtmenu_sound_init(void)
{
    gtmenu_sound_clear();
    seq_driver_init();
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    spu_set_reverb_volume(0x1520, 0x1520);
#ifdef VERSION_EU
    sound_set_rate(50);
    seq_set_rate(50);
#else
    sound_set_rate(60);
    seq_set_rate(60);
#endif
    bgm_current = -1;
    sound_apply_volume_options();
}
#endif
