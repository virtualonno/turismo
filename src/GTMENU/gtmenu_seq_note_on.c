#include "sequence.h"
#include "spu_voice.h"
#include "sequencer.h"
#include "gtmenu_internal.h"

extern struct GtosSequencer g_gtmenu_seq_engine_state;
extern unsigned short k_gtmenu_spu_volume_table[];

void gtmenu_seq_note_on(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur)
{
    struct InstBank *inst;
    struct Prog *prog;
    int v;
    int base_vol;
    int base_pan;
    int i;

    inst = seq->inst;
    prog = inst->progs[trk->prog];
    v = (int)(trk->cur_vol * prog->vol) >> 14;
    base_vol = (int)(k_gtmenu_spu_volume_table[vel] * v) >> 14;
    base_pan = trk->pan + prog->pan;
    for (i = 0; i < (int)prog->count; i++) {
        struct Sample *smpl = &inst->samples[prog->samples[i]];
        if (note >= (int)smpl->min_note && note <= (int)smpl->max_note) {
            int idx = g_gtmenu_seq_engine_state.next_slot;
            int cnt = 0;
            struct GtosSeqSlot *slot = &g_gtmenu_seq_engine_state.slots[idx];
            do {
                idx++;
                slot++;
                if (idx == 25) {
                    idx = 0;
                    slot = g_gtmenu_seq_engine_state.slots;
                }
                cnt++;
                if (slot->handle < 0) {
                    struct VoiceDesc vp;
                    int vol = (int)(smpl->vol * base_vol) >> 14;
                    int pitch_note = note << 8;
                    int pan = smpl->pan + base_pan - 128;
                    int bend = trk->pitch;
                    g_gtmenu_seq_engine_state.next_slot = idx;
                    if (pan < 0) {
                        pan = 0;
                    } else if (pan >= 128) {
                        pan = 127;
                    }
                    slot->seq = seq;
                    slot->trk = trk;
                    slot->prog = prog;
                    slot->smpl = smpl;
                    slot->gate = dur + seq->ticks;
                    slot->pitch = bend;
                    slot->note = note;
                    slot->vel = vel;
                    slot->vol = trk->cur_vol;
                    slot->pan = trk->pan;
                    vp.adsr = smpl->adsr2_and_len;
                    vp.ssa = smpl->spu_off;
                    vp.prio = smpl->prio;
                    vp.length = smpl->adsr1;
                    vp.rev = smpl->rev;
                    if (bend != 0) {
                        int range = (bend > 0) ? smpl->bend_up : smpl->bend_down;
                        pitch_note += (int)(bend * range) >> 5;
                    }
                    vp.pitch = spu_note_to_pitch(pitch_note, smpl->base_note);
                    spu_pan_volume(&vp.vol, vol, pan);
                    gtmenu_voice_play(&slot->handle, &vp);
                    break;
                }
            } while (cnt != 25);
        }
    }
}



void gtmenu_seq_play_tracks(struct GtosSequence *seq)
{
    int i;
    struct GtosSeqTrack *trk;

    for (i = 0, trk = seq->trk; i < 16; i++, trk++) {
        unsigned char *p = trk->ptr;
        if (p == 0) {
            continue;
        }
        trk->delta -= seq->ticks;
        while (trk->delta <= 0) {
            int cmd = *p++;
            if (cmd & 0x80) {
                int vel = p[0];
                int dur = p[1];
                p += 2;
                if (dur & 0x80) {
                    int b;
                    dur &= 0x7f;
                    do {
                        b = *p;
                        dur = (b & 0x7f) + (dur << 7);
                        p++;
                    } while (b & 0x80);
                }
                gtmenu_seq_note_on(seq, trk, cmd & 0x7f, vel, dur + seq->ticks + trk->delta);
            } else if (cmd & 0x40) {
                trk->pitch = (((cmd & 0x3f) << 8) | *p++) - 8192;
            } else if (cmd & 0x20) {
                int sp = trk->sp + 1;
                trk->loop_cnt[sp] = (cmd & 0x1f) + 1;
                trk->loop_ptr[sp] = p;
                trk->sp = sp;
            } else {
                switch (cmd) {
                case 0:
                    p = 0;
                    goto done_trk;
                case 1:
                    cmd = trk->sp + 1;
                    trk->loop_cnt[cmd] = *p++;
                    trk->loop_ptr[cmd] = p;
                    trk->sp = cmd;
                    break;
                case 2:
                    if (trk->loop_cnt[trk->sp] != 0) {
                        if (trk->loop_cnt[trk->sp] != 255) {
                            trk->loop_cnt[trk->sp] = trk->loop_cnt[trk->sp] - 1;
                        }
                        p = trk->loop_ptr[trk->sp];
                    } else {
                        trk->sp--;
                    }
                    break;
                case 3:
                    trk->prog = *p++;
                    break;
                case 4:
                    trk->vol = k_gtmenu_spu_volume_table[*p++];
                    trk->cur_vol = (seq->cur_vol * trk->vol) >> 14;
                    break;
                case 5:
                    trk->pan = *p++;
                    break;
                case 6:
                    seq->tempo = (p[0] << 16) | (p[1] << 8) | p[2];
                    p += 3;
                    break;
                }
            }
            cmd = *p++;
            if (cmd & 0x80) {
                int b;
                cmd &= 0x7f;
                do {
                    b = *p;
                    cmd = (b & 0x7f) + (cmd << 7);
                    p++;
                } while (b & 0x80);
            }
            trk->delta += cmd;
        }
done_trk:
        trk->ptr = p;
    }
}


static void gtmenu_seq_update_slots(void);
void gtmenu_voice_key_off(signed char *h);
void gtmenu_voice_release(signed char *h);
void gtmenu_voice_set_pitch(signed char *h, unsigned short pitch);
void gtmenu_voice_set_volume(signed char *h, struct VolPair *vp);

void gtmenu_seq_tick(void)
{
    struct GtosSequence *s;

    if (g_gtmenu_spu_driver_ready == 0 || g_gtmenu_seq_driver_ready == 0) {
        return;
    }
    for (s = g_gtmenu_seq_engine_state.head; s != 0; s = s->next) {
        s->ticks = 0;
        while (s->acc > 0) {
            s->ticks++;
            s->acc -= s->tempo;
        }
        s->acc += s->step;
        gtmenu_seq_play_tracks(s);
        if (s->fade.count != 0) {
            s->vol += gtmenu_seq_fade_step_gtmenu(&s->fade);
            gtmenu_seq_update_volume_gtmenu(s);
        }
    }
    if (g_gtmenu_seq_engine_state.fade.count != 0) {
        g_gtmenu_seq_engine_state.vol += gtmenu_seq_fade_step_gtmenu(&g_gtmenu_seq_engine_state.fade);
        for (s = g_gtmenu_seq_engine_state.head; s != 0; s = s->next) {
            gtmenu_seq_update_volume_gtmenu(s);
        }
    }
    gtmenu_seq_update_slots();
}

static void gtmenu_seq_update_slots(void)
{
    int i;
    struct GtosSeqSlot *slot;

    for (i = 0, slot = g_gtmenu_seq_engine_state.slots; i < 25; i++, slot++) {
        if (slot->handle < 0) {
            continue;
        }
        if (slot->seq == 0) {
            gtmenu_voice_key_off(&slot->handle);
            gtmenu_voice_release(&slot->handle);
            continue;
        }
        if (slot->gate > 0) {
            slot->gate -= slot->seq->ticks;
            if (slot->gate <= 0) {
                gtmenu_voice_key_off(&slot->handle);
            }
        }
        if (slot->trk->pitch != slot->pitch) {
            struct Sample *smpl = slot->smpl;
            int range = (slot->trk->pitch > 0) ? smpl->bend_up : smpl->bend_down;
            gtmenu_voice_set_pitch(&slot->handle, spu_note_to_pitch((slot->note << 8) + ((int)(range * slot->trk->pitch) >> 5), smpl->base_note));
            slot->pitch = slot->trk->pitch;
        }
        if (slot->trk->cur_vol != slot->vol || slot->trk->pan != slot->pan) {
            struct Prog *prog = slot->prog;
            struct VolPair vp;
            int v1, v2, v;
            int pan;
            v1 = (int)(slot->trk->cur_vol * prog->vol) >> 14;
            v2 = (int)(k_gtmenu_spu_volume_table[slot->vel] * v1) >> 14;
            v = (int)(slot->smpl->vol * v2) >> 14;
            pan = slot->smpl->pan + slot->trk->pan + prog->pan - 128;
            if (pan < 0) {
                pan = 0;
            } else if (pan >= 128) {
                pan = 127;
            }
            spu_pan_volume(&vp, v, pan);
            gtmenu_voice_set_volume(&slot->handle, &vp);
            slot->vol = slot->trk->cur_vol;
            slot->pan = slot->trk->pan;
        }
    }
}
