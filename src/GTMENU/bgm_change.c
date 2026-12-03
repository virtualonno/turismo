#include "gt_sound.h"
#include "gtmenu_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *bgm_seq_names[14];
extern int bgm_current;
extern char bgm_seq[];
extern int inst_bank;
void bgm_start();
void bgm_stop();
int menu_seq_find(char *name);
struct GtosSequence;
struct SeqHdr;
void seq_open(struct GtosSequence *s, struct SeqHdr *hdr, void *inst);

void bgm_change(int idx)
{
    int cur;
    int v2;
    int data;

    cur = bgm_current;
    v2 = inst_bank;
    if (idx != cur) {
        bgm_stop();
        data = menu_seq_find((int)bgm_seq_names[idx]);
        seq_bank_relocate((struct SeqBank *)data);
        seq_open((int)bgm_seq, data + 0xc, v2);
        bgm_current = idx;
        bgm_start();
    }
}
#endif
