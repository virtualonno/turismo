#ifndef GTOS_SEQUENCE_H
#define GTOS_SEQUENCE_H

#include <sequencer.h>

extern struct GtosSequencer g_gtos_sequencer;

void seq_note_on(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur);
void seq_play_tracks(struct GtosSequence *seq);
void seq_stop(struct GtosSequence *s);
void seq_unlink(struct GtosSequence *p);
void seq_init(struct GtosSequence *s, struct SeqHdr *hdr, struct InstBank *inst);
void seq_start(struct GtosSequence *s);
void seq_update_volume(struct GtosSequence *s);
void seq_fade_init(struct GtosSeqFade *f, int from, int to, int ms);
int seq_fade_step(struct GtosSeqFade *f);
void seq_fade_volume(struct GtosSequence *seq, unsigned short to, int ms);
void seq_fade_master_volume(unsigned short to, int ms);

#endif
