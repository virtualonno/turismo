#include "part_table.h"
#include "gt_crt.h"
extern unsigned int k_gtmenu_partcmd_tire_grip[];
extern unsigned int k_gtmenu_partcmd_tire_tread[];

enum {
    GTMENU_PART_CMD_COPY_U8 = 0,
    GTMENU_PART_CMD_COPY_U16 = 1,
    GTMENU_PART_CMD_COPY_U32 = 2,
    GTMENU_PART_CMD_COPY_6B = 3,
    GTMENU_PART_CMD_COPY_NOP = 4,
    GTMENU_PART_CMD_COPY_12B = 5,
    GTMENU_PART_CMD_COPY_13B = 6,
    GTMENU_PART_CMD_COPY_17B = 7,
    GTMENU_PART_CMD_COPY_19B = 8,
    GTMENU_PART_CMD_TIRE_COMPOUND = 9,
    GTMENU_PART_CMD_TIRE_LOAD = 10
};

void apply_part_commands(char *dst_base, char *src_base, unsigned int *cmds, struct DbHdr *db_hdr)
{
    while (*cmds != 0) {
        unsigned int cmd = *cmds;
        char *dst = dst_base + (cmd & 0x3ff);
        char *src = src_base + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case GTMENU_PART_CMD_COPY_U8:
                *dst = *src;
                len = 1;
                break;
            case GTMENU_PART_CMD_COPY_U16:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case GTMENU_PART_CMD_COPY_U32:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case GTMENU_PART_CMD_COPY_6B:
                len = 6;
                break;
            case GTMENU_PART_CMD_COPY_12B:
                len = 12;
                break;
            case GTMENU_PART_CMD_COPY_13B:
                len = 13;
                break;
            case GTMENU_PART_CMD_COPY_17B:
                len = 17;
                break;
            case GTMENU_PART_CMD_COPY_19B:
                len = 19;
                break;
            case GTMENU_PART_CMD_TIRE_COMPOUND:
            {
                int idx;
                unsigned int *sub;
                sub = k_gtmenu_partcmd_tire_grip;
                idx = 36;
                goto do_sub;
            case GTMENU_PART_CMD_TIRE_LOAD:
                idx = 37;
                sub = k_gtmenu_partcmd_tire_tread;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db_hdr + db_hdr->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(dst_base, tab->data + (*(short *)src - 1) * stride, sub, db_hdr);
                }
            }
            case GTMENU_PART_CMD_COPY_NOP:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == GTMENU_PART_CMD_COPY_U8) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        cmds++;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
