#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include "gtmain_internal.h"
#include "replay_list_mode.h"

struct GTScreenDescriptor;
extern struct GTScreenDescriptor tuning_screen;
extern char g_gtmain_mc_replay_contents_buf[];
extern char g_gtmain_menu_work_area[];

void load_as_replay(char *buf, int unused);
int mc_replay_get_block(char *, int, int);
void menu_play_sfx(int);
void kanji_enable(void);
void menu_bgm_poll(void);
int replay_load_list_input(int input, void *unused);
unsigned int calc_edc(unsigned char *, unsigned int);

struct SaveEntry4D {
    char name_and_first_block[34];
    unsigned short blocks;
    char metadata_before_edc[12];
    int edc;
};

struct CardContents4D {
    char header[8];
    struct SaveEntry4D entries[64];
    char fat_and_header_tail[2168];
    char blocks[1024][128];
};

int demo_replay_input(void)
{
    char *p = g_gtmain_menu_runner_ptr;
    struct CardContents4D *card;
    int result;
    int sound;
    int slot;
    int i;
    char *dest;
    char *data;
    int size;
    int edc;

    menu_bgm_poll();
    result = 0;
    if (p[0] != 0) {
            kanji_enable();
            card = (struct CardContents4D *)g_gtmain_mc_replay_contents_buf;
            slot = replay_load_list_input(p + 2, (char *)card - 512);
            switch (slot) {
            case -1:
                break;
            case -2:
                sound = 2;
                goto notify;
            case 64:
                sound = 4;
        notify:
                result = 1;
                menu_play_sfx(sound);
                goto done;
            default:
                menu_play_sfx(5);
                i = 0;
                dest = g_gtmain_menu_work_area;
                for (;;) {
                    int block = mc_replay_get_block(g_gtmain_mc_replay_block_map, slot, i);
                    printf("%d ", block);
                    result = block;
                    if (result < 0)
                        break;
                    memcpy(dest, card->blocks[result], 128);
                    dest += 128;
                    ++i;
                }
                size = card->entries[slot].blocks * 128;
                edc = card->entries[slot].edc;
                data = g_gtmain_menu_work_area;
                if (edc != (int)calc_edc((unsigned char *)data, (unsigned int)size)) {
                    printf("    edc error.\n");
                    return 0;
                }
                load_as_replay(data, size);
                menu_stack_push(&tuning_screen);
                return 3;
            }
    }
    done:
    return result;
}

void replay_list_draw(int, int, int, int, int, int, int);
void draw_replay_picture(int ot, int x, int y, int r, int g, int b);

int demo_replay_draw(int ot, int x, int y, int fb_y, int alpha)
{
    int h;
    replay_list_draw(ot, x, y, fb_y, alpha, 3, 0);
    h = alpha >> 1;
    draw_replay_picture(ot + 8000, x, y, h, h, h);
    return 0;
}

int mc_build_replay_list(char *buf, int size, int mode, int exec_mode, int course, int run_mode);

int demo_replay_init(void)
{
    mc_build_replay_list((int)g_gtmain_mc_replay_block_map, 0, REPLAY_LIST_LOAD, 0, 0, 0);
    return 0;
}
