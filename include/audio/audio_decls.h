#ifndef GT_AUDIO_DECLS_H
#define GT_AUDIO_DECLS_H

#include "audio/sound_entry_def.h"

extern void xa_stop(int wait);
extern unsigned char k_gtos_dualshock_act_align[8];
extern int xa_apply_filter(void);
extern void load_sfx_bank(int index);
extern void spu_enable_audio(void);
extern void sfx_play_entry(SoundEntry *entry, int vol, int pan, int prio);
extern void sfx_play_stereo(SoundEntry *entry, int stereo);
extern void sound_vsync(void);
extern void spu_set_transfer_mode(int mode);
extern short k_gtmain_z_flip_matrix[10];
extern void disc_check_reset(void);
extern void xa_stream_start(void);

#endif
