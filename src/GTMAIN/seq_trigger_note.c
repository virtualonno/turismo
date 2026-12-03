#include "sound_driver.h"
#include "sequencer.h"

extern struct GtosSequencer g_gtmain_seq_engine_state;
extern unsigned short k_gtmain_seq_velocity_vol_tbl[];

void seq_trigger_note(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur)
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
    base_vol = (int)(k_gtmain_seq_velocity_vol_tbl[vel] * v) >> 14;
    base_pan = trk->pan + prog->pan;
    for (i = 0; i < (int)prog->count; i++) {
        struct Sample *smpl = &inst->samples[prog->samples[i]];
        if (note >= (int)smpl->min_note && note <= (int)smpl->max_note) {
            int idx = g_gtmain_seq_engine_state.next_slot;
            int cnt = 0;
            struct GtosSeqSlot *slot = &g_gtmain_seq_engine_state.slots[idx];
            do {
                idx++;
                slot++;
                if (idx == 25) {
                    idx = 0;
                    slot = g_gtmain_seq_engine_state.slots;
                }
                cnt++;
                if (slot->handle < 0) {
                    struct VoiceDesc vp;
                    int vol = (int)(smpl->vol * base_vol) >> 14;
                    int pitch_note = note << 8;
                    int pan = smpl->pan + base_pan - 128;
                    int bend = trk->pitch;
                    g_gtmain_seq_engine_state.next_slot = idx;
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
                    vp.pitch = voice_note_to_pitch(pitch_note, smpl->base_note);
                    voice_pan_volume(&vp.vol, vol, pan);
                    voice_play(&slot->handle, &vp);
                    break;
                }
            } while (cnt != 25);
        }
    }
}



void seq_step_tracks(struct GtosSequence *seq)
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
            if (cmd & SEQ_CMD_NOTE) {
                int vel = p[0];
                int dur = p[1];
                p += 2;
                if (dur & SEQ_VLQ_MORE) {
                    int b;
                    dur &= SEQ_VLQ_DATA_MASK;
                    do {
                        b = *p;
                        dur = (b & SEQ_VLQ_DATA_MASK) + (dur << 7);
                        p++;
                    } while (b & SEQ_VLQ_MORE);
                }
                seq_trigger_note(seq, trk, cmd & SEQ_CMD_NOTE_MASK, vel, dur + seq->ticks + trk->delta);
            } else if (cmd & SEQ_CMD_PITCH) {
                trk->pitch = (((cmd & SEQ_CMD_PITCH_MASK) << 8) | *p++) - 8192;
            } else if (cmd & SEQ_CMD_SHORT_LOOP) {
                int sp = trk->sp + 1;
                trk->loop_cnt[sp] = (cmd & SEQ_CMD_SHORT_LOOP_MASK) + 1;
                trk->loop_ptr[sp] = p;
                trk->sp = sp;
            } else {
                switch (cmd) {
                case SEQ_OP_END:
                    p = 0;
                    goto done_trk;
                case SEQ_OP_LOOP_BEGIN:
                    cmd = trk->sp + 1;
                    trk->loop_cnt[cmd] = *p++;
                    trk->loop_ptr[cmd] = p;
                    trk->sp = cmd;
                    break;
                case SEQ_OP_LOOP_END:
                    if (trk->loop_cnt[trk->sp] != 0) {
                        if (trk->loop_cnt[trk->sp] != SEQ_LOOP_INFINITE) {
                            trk->loop_cnt[trk->sp] = trk->loop_cnt[trk->sp] - 1;
                        }
                        p = trk->loop_ptr[trk->sp];
                    } else {
                        trk->sp--;
                    }
                    break;
                case SEQ_OP_PROGRAM:
                    trk->prog = *p++;
                    break;
                case SEQ_OP_VOLUME:
                    trk->vol = k_gtmain_seq_velocity_vol_tbl[*p++];
                    trk->cur_vol = (seq->cur_vol * trk->vol) >> 14;
                    break;
                case SEQ_OP_PAN:
                    trk->pan = *p++;
                    break;
                case SEQ_OP_TEMPO:
                    seq->tempo = (p[0] << 16) | (p[1] << 8) | p[2];
                    p += 3;
                    break;
                }
            }
            cmd = *p++;
            if (cmd & SEQ_VLQ_MORE) {
                int b;
                cmd &= SEQ_VLQ_DATA_MASK;
                do {
                    b = *p;
                    cmd = (b & SEQ_VLQ_DATA_MASK) + (cmd << 7);
                    p++;
                } while (b & SEQ_VLQ_MORE);
            }
            trk->delta += cmd;
        }
done_trk:
        trk->ptr = p;
    }
}

extern char sound_initialized[];
extern char seq_initialized[];

int seq_fade_tick(struct GtosSeqFade *f);
void seq_update_volumes(struct GtosSequence *s);
static void seq_update_voices(void);
void voice_key_off(signed char *h);
void voice_release(signed char *h);
void voice_set_pitch(signed char *h, unsigned short pitch);

void seq_update(void)
{
    struct GtosSequence *s;

    if (*(int *)sound_initialized == 0 || *(int *)seq_initialized == 0) {
        return;
    }
    for (s = g_gtmain_seq_engine_state.head; s != 0; s = s->next) {
        s->ticks = 0;
        while (s->acc > 0) {
            s->ticks++;
            s->acc -= s->tempo;
        }
        s->acc += s->step;
        seq_step_tracks(s);
        if (s->fade.count != 0) {
            s->vol += seq_fade_tick(&s->fade);
            seq_update_volumes(s);
        }
    }
    if (g_gtmain_seq_engine_state.fade.count != 0) {
        g_gtmain_seq_engine_state.vol += seq_fade_tick(&g_gtmain_seq_engine_state.fade);
        for (s = g_gtmain_seq_engine_state.head; s != 0; s = s->next) {
            seq_update_volumes(s);
        }
    }
    seq_update_voices();
}

static void seq_update_voices(void)
{
    int i;
    struct GtosSeqSlot *slot;

    for (i = 0, slot = g_gtmain_seq_engine_state.slots; i < 25; i++, slot++) {
        if (slot->handle < 0) {
            continue;
        }
        if (slot->seq == 0) {
            voice_key_off(&slot->handle);
            voice_release(&slot->handle);
            continue;
        }
        if (slot->gate > 0) {
            slot->gate -= slot->seq->ticks;
            if (slot->gate <= 0) {
                voice_key_off(&slot->handle);
            }
        }
        if (slot->trk->pitch != slot->pitch) {
            struct Sample *smpl = slot->smpl;
            int range = (slot->trk->pitch > 0) ? smpl->bend_up : smpl->bend_down;
            voice_set_pitch(&slot->handle, voice_note_to_pitch((slot->note << 8) + ((int)(range * slot->trk->pitch) >> 5), smpl->base_note));
            slot->pitch = slot->trk->pitch;
        }
        if (slot->trk->cur_vol != slot->vol || slot->trk->pan != slot->pan) {
            struct Prog *prog = slot->prog;
            struct VolPair vp;
            int v1, v2, v;
            int pan;
            v1 = (int)(slot->trk->cur_vol * prog->vol) >> 14;
            v2 = (int)(k_gtmain_seq_velocity_vol_tbl[slot->vel] * v1) >> 14;
            v = (int)(slot->smpl->vol * v2) >> 14;
            pan = slot->smpl->pan + slot->trk->pan + prog->pan - 128;
            if (pan < 0) {
                pan = 0;
            } else if (pan >= 128) {
                pan = 127;
            }
            voice_pan_volume(&vp, v, pan);
            voice_set_volume(&slot->handle, &vp);
            slot->vol = slot->trk->cur_vol;
            slot->pan = slot->trk->pan;
        }
    }
}
