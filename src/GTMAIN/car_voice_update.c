#include "sound_driver.h"
#include "sound_entry_def.h"

extern unsigned char g_gtmain_sfx_volume_setting;
extern int g_gtmain_sfx_entry_table;
void voice_set_pitch();
void voice_key_off();
void voice_release();
void car_voice_update(signed char *handle, int id, int vol, int pan, int priority, int pitch)
{
    SoundEntry *entry;
    int p;
    struct VoiceDesc param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0)
#else
    if (g_gtmain_sfx_volume_setting == 0)
#endif
    {
        if (vol != 0) {
            entry = (SoundEntry *)(id * 20 + g_gtmain_sfx_entry_table);
#if defined(VERSION_US) || defined(VERSION_EU)
            vol *= g_gtmain_sfx_volume_setting + 1;
            vol /= 256;
#endif
            if (vol >= 0x4000) {
                vol = 0x3fff;
            }
            voice_pan_volume(&param.vol, (vol * entry->volume) / 0x4000, pan);
            p = voice_note_to_pitch(entry->note << 8, entry->base_note);
            p *= pitch;
            p /= 0x1000;
            if (*handle >= 0) {
                voice_set_pitch(handle, p & 0xffff);
                voice_set_volume(handle, &param.vol);
            } else {
                param.pitch = p;
                param.length = entry->adsr1;
                param.adsr = entry->adsr;
                param.ssa = entry->ssa;
                if (priority < 0) {
                    param.prio = entry->prio;
                } else {
                    param.prio = priority;
                }
                param.rev = entry->rev;
                voice_play(handle, &param);
            }
        } else if (*handle >= 0) {
            voice_key_off(handle);
            voice_release(handle);
        }
    }
}
