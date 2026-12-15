void apply_part_commands(char *spec, char *part_data, unsigned int *cmds, struct DbHdr *db)
{
    while (*cmds != PART_CMD_END) {
        unsigned int cmd = *cmds;
        char *dst = spec + (cmd & 0x3ff);
        char *src = part_data + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case PART_COPY_U8:
                *dst = *src;
                len = 1;
                break;
            case PART_COPY_U16:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case PART_COPY_U32:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case PART_COPY_6B:
                len = 6;
                break;
            case PART_COPY_12B:
                len = 12;
                break;
            case PART_COPY_13B:
                len = 13;
                break;
            case PART_COPY_17B:
                len = 17;
                break;
            case PART_COPY_19B:
                len = 19;
                break;
            case PART_COPY_TIRE_COMPOUND:
            {
                int idx;
                unsigned int *sub;
                sub = TIRE_COMPOUND_COMMANDS;
                idx = 36;
                goto do_sub;
            case PART_COPY_TIRE_LOAD:
                idx = 37;
                sub = TIRE_LOAD_COMMANDS;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db + db->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(spec, tab->data + (*(short *)src - 1) * stride, sub, db);
                }
            }
                /* fallthrough */
            case PART_COPY_NOP:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == PART_COPY_U8) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        cmds++;
    }
}
