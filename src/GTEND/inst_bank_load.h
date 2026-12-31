#ifndef GTEND_INST_BANK_LOAD_H
#define GTEND_INST_BANK_LOAD_H

#include "audio/inst_bank.h"
#include "sound_entry.h"

void gtend_load_inst_bank(struct InstBank *bank, unsigned int spu_addr, void *buf, int header_size, int index);

extern void sound_entry_play_stereo(SoundEntry *entry, int stereo);

#endif
