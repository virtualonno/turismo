#include "memory_card_state.h"
#include "gt_crt.h"
#include "gtos_internal.h"

typedef struct {
    unsigned char hi;
    unsigned char lo;
} SjisPair;

typedef struct {
    short magic;
    unsigned char icon_flag;
    unsigned char blocks;
    SjisPair title[32];
    unsigned char reserved[28];
    unsigned char icon_data[416];
} McSaveHeader;

extern unsigned char k_gtos_mc_icon_game_save_lzss[];
extern unsigned char k_gtos_mc_icon_replay_save_lzss[];
extern unsigned char k_gtos_mc_icon_setting_save_lzss[];

void *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem);

#define SAVE_HEADER ((McSaveHeader *)g_gtos_gpu_pkt_pool0[2])

enum {
    MC_HDR_MODE_GAME = 0,
    MC_HDR_MODE_REPLAY = 1,
    MC_HDR_MODE_SETTING = 2
};

void mc_init_save_header(void)
{
    McSaveHeader *save = SAVE_HEADER;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;
    unsigned char *title;
    int i;
    unsigned int ch;

    crt_memset(save, 0, 0x1f000);
    title = (unsigned char *)mc->title;
    if (mc->is_load == 0) {
        ch = (unsigned char)mc->title[0];
        save->magic = 0x4353;
#if defined(VERSION_US) || defined(VERSION_EU)
        SAVE_HEADER->icon_flag = 0x11;
#else
        SAVE_HEADER->icon_flag = 0x13;
#endif
        SAVE_HEADER->blocks = mc->blocks;
        if (ch != 0) {
            i = 0;
            do {
                ch = (ch << 8) | title[1];
                title += 2;
                ch = jis_to_sjis(ch & 0x7f7f);
                save->title[i].hi = ch >> 8;
                save->title[i].lo = ch;
                ch = *title;
                i++;
            } while (ch != 0);
        }
        switch (mc->mode) {
        case MC_HDR_MODE_SETTING:
            gtzip_decompress(save->icon_data, k_gtos_mc_icon_setting_save_lzss, 416);
            break;
        case MC_HDR_MODE_REPLAY:
            gtzip_decompress(save->icon_data, k_gtos_mc_icon_replay_save_lzss, 416);
            break;
        case MC_HDR_MODE_GAME:
        default:
            gtzip_decompress(save->icon_data, k_gtos_mc_icon_game_save_lzss, 416);
            game_data_pack(mc->buf + 512);
            break;
        }
    }
}
