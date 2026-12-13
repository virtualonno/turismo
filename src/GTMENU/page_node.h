#ifndef GTMENU_PAGE_NODE_H
#define GTMENU_PAGE_NODE_H

/* A parsed page is a list of nodes, each pointing to its element: text, image, table, box or break. */

#include "page_table.h"

typedef struct {
    int type;
    int flags;
    int after_flags_reserved;
    char *text;
    int len;
} PageText;

typedef struct {
    int type;
    unsigned int flags;
    union {
        struct { short w, h; } dim;
        int word;
    } size;
    char name[32];
    char tag[32];
    unsigned int color;
} PageImage;

typedef struct {
    int type;
    int flags;
    short w;
    short h;
} PageBox;

typedef struct {
    int type;
    int flags;
} PageBreak;

typedef struct PageNode {
    union {
        void *raw;
        int *type;
        PageText *text;
        PageImage *image;
        PageTable *table;
        PageBox *box;
        PageBreak *brk;
    } data;
    struct PageNode *next;
} PageNode;

typedef struct PageNodeList {
    PageNode *head;
    PageNode *tail;
} PageNodeList;

/* The page parser's state: while it is inside a table cell, nodes go to that cell. */
typedef struct {
    unsigned int flags;
    unsigned char after_flags_padding[76];
    int glyph_italic_slant;
    unsigned char after_italic_slant_padding[60];
    PageNode *table;
    PageCell *cell;
    unsigned char before_table_cursor_padding[8];
    union {
        int word;
        unsigned short halves[2];
    } table_cursor;
} PageParseState;

#define PAGE_PARSE_IN_CELL 0x200
#define PAGE_PARSE_IN_CAPTION 0x400   /* text goes to the active table's caption */

/* The current cell, then the current row's cell count and the table's row count. */
typedef struct {
    PageCell *cell;
    int cursor_reserved_first;
    int cursor_reserved_second;
    unsigned short row_cells;
    unsigned short rows;
} PageCellCursor;

typedef struct {
    int *image_type;
    int *unused_slot_1;
    int *text_type;
    int *table_type;
    int *tag_type;
    int *unused_slot_5;
    PageNode *image_node;
} PageLastDrawnNodes;

/* The table being filled: PageParseState.table. */
extern PageNode *g_gtmenu_page_active_table_node;
extern PageCellCursor g_gtmenu_page_cell_cursor;
extern PageParseState g_gtmenu_page_parse_flags;
extern PageLastDrawnNodes g_gtmenu_page_last_drawn_nodes;

#define PAGE_NODE_TEXT 0x8000
#define PAGE_NODE_IMAGE 0x8001
#define PAGE_NODE_ANCHOR 0x8003
#define PAGE_NODE_TABLE 0x8004
#define PAGE_NODE_BOX 0x8005
#define PAGE_NODE_SPACED_BREAK 0x803d

#define PAGE_IMAGE_BACKGROUND 0x01000000U
#define PAGE_IMAGE_SOLID 0x02000000U

typedef struct {
    int type;
    int flags;
    int after_flags_reserved;
    unsigned char *text;
    int len;
} PageTextDrawNode;

typedef struct {
    unsigned char tag;
    unsigned char after_tag_padding[3];
    int flags;
} TagNode;

typedef struct {
    int type;
    unsigned int flags : 31;
    signed int active : 1;
} MenuPayload;

typedef struct {
    MenuPayload *data;
    int next;
} MenuNode;

enum {
    PAGE_TAG_ANCHOR = 1,
    PAGE_TAG_ITALIC_02 = 2,
    PAGE_TAG_ITALIC_03 = 3,
    PAGE_TAG_ITALIC_04 = 4,
    PAGE_TAG_AREA = 5,
    PAGE_TAG_ITALIC_06 = 6,
    PAGE_TAG_BOLD = 7,
    PAGE_TAG_BASEFONT = 9,
    PAGE_TAG_BODY = 0xd,
    PAGE_TAG_BR = 0xe,
    PAGE_TAG_CAPTION = 0xf,
    PAGE_TAG_CENTER = 0x10,
    PAGE_TAG_BOLD_11 = 0x11,
    PAGE_TAG_DD = 0x14,
    PAGE_TAG_DIV = 0x17,
    PAGE_TAG_DL = 0x18,
    PAGE_TAG_DT = 0x19,
    PAGE_TAG_FONT = 0x1b,
    PAGE_TAG_HEADING = 0x1c,
    PAGE_TAG_FRAMESET = 0x1e,
    PAGE_TAG_H1 = 0x1f,
    PAGE_TAG_H2 = 0x20,
    PAGE_TAG_H3 = 0x21,
    PAGE_TAG_H4 = 0x22,
    PAGE_TAG_H5 = 0x23,
    PAGE_TAG_H6 = 0x24,
    PAGE_TAG_HR = 0x27,
    PAGE_TAG_ITALIC = 0x28,
    PAGE_TAG_IMG = 0x29,
    PAGE_TAG_MAP = 0x2f,
    PAGE_TAG_OL = 0x33,
    PAGE_TAG_SKIP_BYTE = 0x34,
    PAGE_TAG_PARAGRAPH = 0x35,
    PAGE_TAG_ITALIC_36 = 0x36,
    PAGE_TAG_LIST_ITEM = 0x3a,
    PAGE_TAG_STRONG = 0x3d,
    PAGE_TAG_TABLE = 0x40,
    PAGE_TAG_TD = 0x41,
    PAGE_TAG_TEXT = 0x42,
    PAGE_TAG_TH = 0x44,
    PAGE_TAG_TR = 0x46,
    PAGE_TAG_UNDERLINE = 0x48,
    PAGE_TAG_UL = 0x49,
    PAGE_TAG_VAR = 0x4a,
    PAGE_TAG_MAP_OPEN = 0x8006
};

PageNode *new_page_node(void);
void *alloc_page_data(int size);
void append_page_box(PageNode **list, int flags, int h, int w);
void append_page_image(PageNode **list, int align, char *name, char *tag);

#endif
