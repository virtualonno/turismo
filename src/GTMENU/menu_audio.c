#include "menu_sfx.h"
#include <sys/types.h>
#include <libetc.h>
#include "gt_crt.h"
#include "heap.h"
#include "inst_bank.h"
#include "gt_sound.h"
#include "sequence_bank.h"
#include "vsync_node.h"
#include "gtmenu_internal.h"

static struct VSyncNode sound_vsync_node;
static int bgm_current;
static unsigned short bgm_volume;
static unsigned short se_volume;
#ifdef VERSION_WEST
static int g_gtmenu_west_sfx_desc_offset;
#endif
static struct VoiceDesc g_gtmenu_sfx_voice_desc;
static struct GtosSequence bgm_seq;
static char inst_bank_buf[0x2800];
static int inst_bank;

#ifdef VERSION_WEST
/* Set the sequencer and sound-effect volumes from the saved 0-255 volume options. */
extern int option_bgm_volume;
extern int option_se_volume;

int sound_apply_volume_options(void)
{
    unsigned char music = *(unsigned char *)&option_bgm_volume;
    int effects;
    int scaled;

    seq_set_master_volume(((music << 14) - music) / 255);
    effects = *(unsigned char *)&option_se_volume;
    scaled = (effects << 14) - effects;
    bgm_volume = 0x3fff;
    se_volume = scaled / 255;
    return scaled >> 31;
}
#endif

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
#ifdef VERSION_WEST
    sound_apply_volume_options();
#else
    bgm_volume = 0x3fff;
    se_volume = 0x3fff;
#endif
}

/* Shut the sound driver down. */

void gtmenu_sound_quit(void)
{
    sound_quit();
}

/* Hook the sound driver's per-frame step into the VSync list. */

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
    crt_memset(inst_bank_buf, 0, sizeof(inst_bank_buf));
    crt_memset(&bgm_seq, 0, sizeof(bgm_seq));
}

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

/* The menu's BGM sequence files. */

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

int menu_seq_find(char *name);

void bgm_change(int idx)
{
    int cur = bgm_current;
    int bank = inst_bank;
    int data;

    if (idx != cur) {
#ifdef VERSION_WEST
        bgm_stop();
#endif
        data = menu_seq_find(bgm_seq_names[idx]);
        seq_bank_relocate((struct SeqBank *)data);
        seq_open(&bgm_seq, ((struct SeqBank *)data)->entries, (void *)bank);
        bgm_current = idx;
#ifdef VERSION_WEST
        bgm_start();
#endif
    }
}

/* Restart the BGM sequence and fade it in to the BGM volume. */

void bgm_start(void)
{
    struct GtosSequence *seq = &bgm_seq;
    seq_play(seq);
    seq_set_volume_fade(seq, bgm_volume, 0x64);
}

/* Fade the BGM sequence out and stop it. */

void bgm_stop(void)
{
    struct GtosSequence *seq = &bgm_seq;
    seq_set_volume_fade(seq, 0, 0x3e8);
    seq_stop(seq);
}

/* Restart the BGM sequence, fading it in to the BGM volume over ms milliseconds. */

void bgm_start_fade(int ms)
{
    struct GtosSequence *seq = &bgm_seq;
    seq_play(seq);
    seq_set_volume_fade(seq, bgm_volume, ms);
}

/* The BGM volume, 0 to 0x3fff. */

int bgm_get_volume(void)
{
    return bgm_volume;
}

int sfx_get_volume(void)
{
    return se_volume;
}

static void bgm_set_volume(int volume)
{
    bgm_volume = volume;
}

void sfx_set_volume(int volume)
{
    se_volume = volume;
}

/* Menu sound effects: each id plays an instrument-bank sample at its own volume and pan. */

static void sfx_trigger_voice(struct Sample *desc, int ch, int note, int vol, int pan)
{
    struct VoiceDesc *cmd = &g_gtmenu_sfx_voice_desc;
    voice_pan_volume(&cmd->vol, vol, pan);
    if (note >= 0) {
        cmd->pitch = voice_note_to_pitch(note << 8, desc->base_note);
    } else {
        cmd->pitch = voice_note_to_pitch(desc->min_note << 8, desc->base_note);
    }
    cmd->length = desc->adsr1;
    cmd->adsr = desc->adsr2_and_len;
    cmd->ssa = desc->spu_off;
    cmd->prio = desc->prio;
    cmd->rev = desc->rev;
    voice_play((signed char *)ch, cmd);
}

struct SeEntry {
    unsigned char id;
    signed char note;
    unsigned char vol;
    unsigned char pan;
};

#if defined(VERSION_US) || defined(VERSION_EU)
struct SeEntry g_gtmenu_sfx_entry_table[12] = {
    { 0, -1, 40, 64 }, { 1, -1, 70, 64 }, { 2, -1, 70, 64 }, { 3, -1, 60, 64 },
    { 4, -1, 80, 64 }, { 5, -1, 50, 64 }, { 6, -1, 50, 64 }, { 7, -1, 80, 64 },
    { 8, -1, 60, 0 }, { 9, -1, 60, 127 }, { 10, -1, 60, 0 }, { 11, -1, 60, 127 },
};
#else
struct SeEntry g_gtmenu_sfx_entry_table[13] = {
    { 0, -1, 40, 64 }, { 1, -1, 70, 64 }, { 2, -1, 70, 64 }, { 3, -1, 60, 64 },
    { 4, -1, 80, 64 }, { 5, -1, 50, 64 }, { 6, -1, 50, 64 }, { 7, -1, 80, 64 },
    { 8, -1, 60, 0 }, { 9, -1, 60, 127 }, { 10, -1, 60, 0 }, { 11, -1, 60, 127 },
    { 12, -1, 85, 64 },
};
#endif
int g_gtmenu_exit_flags = 0;

void menu_play_sfx_gtmenu(int id)
{
    int vol;
    struct SeEntry *e;
    int bank;

    vol = se_volume;
    e = g_gtmenu_sfx_entry_table + id;
    vol = vol * e->vol >> 7;
    bank = inst_bank;
    if (id == SHOP_SFX_BUY || id == SHOP_SFX_SELL) {
        struct SeEntry *pair = g_gtmenu_sfx_entry_table + (id + 1);
        int pair_vol = se_volume * pair->vol >> 7;
#if defined(VERSION_US) || defined(VERSION_EU)
        sfx_trigger_voice(((struct InstBank *)bank)->samples + (pair->id + g_gtmenu_west_sfx_desc_offset), 0, pair->note, pair_vol, pair->pan);
#else
        sfx_trigger_voice(((struct InstBank *)bank)->samples + pair->id, 0, pair->note, pair_vol, pair->pan);
#endif
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    sfx_trigger_voice(((struct InstBank *)bank)->samples + (e->id + g_gtmenu_west_sfx_desc_offset), 0, e->note, vol, e->pan);
#else
    sfx_trigger_voice(((struct InstBank *)bank)->samples + e->id, 0, e->note, vol, e->pan);
#endif
}
