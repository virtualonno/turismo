#include <sys/types.h>
#include <libetc.h>
#include "gt_crt.h"
#include "heap.h"
#include "inst_bank.h"
#include "gt_sound.h"
#include "sequence_bank.h"
#include "vsync_node.h"
#include "gtmenu_internal.h"

/* Shut the sound driver down. */

void gtmenu_sound_quit(void)
{
    sound_quit();
}

/* Hook the sound driver's per-frame step into the VSync list. */

extern struct VSyncNode sound_vsync_node;

void sound_vsync_install(void)
{
    sound_vsync_node.fn = gtmenu_sound_vsync;
    sound_vsync_node.prio = -1;
    vsync_cb_register(&sound_vsync_node);
}

/* Removes the vertical-blank callback. */

static void gtmenu_sound_stop_vsync(void)
{
    VSyncCallback(0);
}

/* Zero the instrument bank and the BGM sequence before the sound driver starts. */

void gtmenu_sound_clear(void)
{
    inst_bank = 0;
    crt_memset((int)inst_bank_buf, 0, 0x2800);
    crt_memset((int)bgm_seq, 0, 0x2a8);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_west_sfx_desc_offset;
#endif

void gtmenu_load_inst_bank(char *name)
{
    struct InstBank *file;
    struct InstBank *bank;
    char *buf;
#if defined(VERSION_US) || defined(VERSION_EU)
    int sum, i;
    int count;
    struct Prog **progs;
#endif

    file = (struct InstBank *)menu_img_load(name);
    bank = inst_bank_relocate(file, 0x1010);
    spu_dma_upload(0x1010, bank->spu_data, bank->spu_data_size);
    buf = inst_bank_buf;
    crt_memcpy(buf, file, bank->header_size);
    inst_bank = (int)inst_bank_relocate((struct InstBank *)buf, 0x1010);
    heap_free(file);
#if defined(VERSION_US) || defined(VERSION_EU)
    sum = 0;
    count = 9;
    progs = ((struct InstBank *)inst_bank)->progs;
    for (i = 0; i < count; i++) {
        sum += progs[i]->count;
    }
    g_gtmenu_west_sfx_desc_offset = sum;
#endif
}

/* The menu's BGM sequence files, and Japan's loader of one into the BGM sequence. */

static const char g_bgm_seq_0[];
static const char g_bgm_seq_1[];
static const char g_bgm_seq_2[];
static const char g_bgm_seq_3[];
static const char g_bgm_seq_4[];
static const char g_bgm_seq_5[];
static const char g_bgm_seq_6[];
static const char g_bgm_seq_7[];
static const char g_bgm_seq_8[];
static const char g_bgm_seq_9[];
static const char g_bgm_seq_10[];
static const char g_bgm_seq_11[];
static const char g_bgm_seq_12[];
static const char g_bgm_seq_13[];
char *bgm_seq_names[14] = {
    (char *)g_bgm_seq_0, (char *)g_bgm_seq_1, (char *)g_bgm_seq_2, (char *)g_bgm_seq_3, (char *)g_bgm_seq_4, (char *)g_bgm_seq_5, (char *)g_bgm_seq_6,
    (char *)g_bgm_seq_7, (char *)g_bgm_seq_8, (char *)g_bgm_seq_9, (char *)g_bgm_seq_10, (char *)g_bgm_seq_11, (char *)g_bgm_seq_12, (char *)g_bgm_seq_13,
};
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern int bgm_current;
extern char bgm_seq[];
extern int inst_bank;
int menu_seq_find(char *name);
void seq_open(struct GtosSequence *s, struct SeqHdr *hdr, void *inst);

void bgm_change(int idx)
{
    int cur;
    int bank;
    int data;

    cur = bgm_current;
    bank = inst_bank;
    if (idx != cur) {
        data = menu_seq_find((int)bgm_seq_names[idx]);
        seq_bank_relocate((struct SeqBank *)data);
        seq_open((struct GtosSequence *)bgm_seq, (struct SeqHdr *)(data + 0xc), (void *)bank);
        bgm_current = idx;
    }
}
#endif

static const char g_bgm_seq_13[12] = "nissan.seq";
static const char g_bgm_seq_12[8] = "che.seq";
static const char g_bgm_seq_11[12] = "toyota.seq";
static const char g_bgm_seq_10[12] = "mazda.seq";
static const char g_bgm_seq_9[12] = "honda.seq";
static const char g_bgm_seq_8[12] = "subaru.seq";
static const char g_bgm_seq_7[8] = "tvr.seq";
static const char g_bgm_seq_6[12] = "mitsu.seq";
static const char g_bgm_seq_5[8] = "chr.seq";
static const char g_bgm_seq_4[12] = "aston.seq";
static const char g_bgm_seq_3[12] = "wash.seq";
static const char g_bgm_seq_2[8] = "gtf.seq";
static const char g_bgm_seq_1[8] = "map.seq";
static const char g_bgm_seq_0[12] = "home.seq";
