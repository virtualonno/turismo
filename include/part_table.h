#ifndef PART_TABLE_H
#define PART_TABLE_H

/* Car and part database: a 16-byte header, then one entry per table holding the
   table's offset; each table keeps its row count at 0x0e, its text at 0x10, its row stride
   at 0x14 and rows, numbered from 1, at 0x18. */
struct DbEnt { int off, entry_mid_gap, entry_tail_gap; };
struct DbHdr {
    char pad[16];
    struct DbEnt ents[40];
};
/* A table's text: a group count, then a pointer to each group; a group is a 16-bit entry
   count, then entries of a length byte, the text and its NUL. */
struct PackedText {
    int count;
    unsigned char *groups[1];
};
struct Tab {
    char pad[14];
    unsigned short count;
    struct PackedText *text;
    int stride;
    char data[1];
};

/* Packed 32-bit bytecode commands executed by apply_part_commands():
 *   bits [31:24] opcode: 1 = copy from part row to CarSpec, 2 = percentage scale
 *   bits [23:20] size/sub-op: for opcode 1 -> 0:1B, 1:2B, 2:4B, 3:6B, 5:12B,
 *                6:13B, 7:17B, 8:19B, 9:tire_compound subtable, 10:tire_load subtable;
 *                for opcode 2 -> 0:scale byte by *(unsigned char *)src / 100, 1:scale halfword by *(unsigned char *)src / 100
 *   bits [19:10] source byte offset within the part table row
 *   bits [ 9: 0] destination byte offset within CarSpec */
#define PART_COPY_U8              0u
#define PART_COPY_U16             1u
#define PART_COPY_U32             2u
#define PART_CMD_COPY(sz, s, d)   ((1u << 24) | ((unsigned int)(sz) << 20) | ((unsigned int)(s) << 10) | (unsigned int)(d))
#define PART_CMD_SCALE_U8(s, d)   ((2u << 24) | ((unsigned int)(s) << 10) | (unsigned int)(d))
#define PART_CMD_SCALE_U16(s, d)  ((2u << 24) | (1u << 20) | ((unsigned int)(s) << 10) | (unsigned int)(d))
#define PART_CMD_END              0u

void apply_part_commands(char *spec, char *part_data, unsigned int *cmds, struct DbHdr *db);
char *table_row(int table, int id, struct DbHdr *db);

struct PartLabel {
    short part;
    char *label;
};

struct PartLabelLink {
    int item;
    struct PartLabel *slot;
};

#endif
