#include "page_layout_types.h"

typedef struct {
    unsigned int type;
    int x;
    int y;
    char *text;
} TextCommand;

typedef struct TextNode {
    TextCommand *command;
    struct TextNode *next;
} TextNode;

extern TextExtent measure_text_span(TextExtent, char *);
extern TextExtent measure_text_control(TextExtent extent, unsigned char code);

TextExtent measure_text_nodes(TextNode *list)
{
    TextExtent bounds;
    TextExtent cursor;
    TextNode *node;

    bounds.raw = 0;
    cursor.raw = 0;
    node = list;
    while (node != 0) {
        if (node->command->type == 0x8000)
            cursor = measure_text_span(cursor, node->command->text);
        else
            cursor = measure_text_control(cursor, *(unsigned char *)node->command - 8);
        bounds.s.width = bounds.s.width < cursor.s.width ? cursor.s.width : bounds.s.width;
        node = node->next;
    }
    bounds.s.height += cursor.s.height;
    return bounds;
}

extern short g_gtmenu_page_font_width;

TextExtent measure_text_span(TextExtent extent, char *text)
{
    int i;
    int w;
    int cw;

    i = 0;
    cw = g_gtmenu_page_font_width;
    w = 0;
    while (text[i] != 0) {
        if ((unsigned char)text[i] & 0x80) {
            w += cw;
            i += 2;
        } else {
            w += cw;
            i++;
        }
    }
    extent.s.width += w;
    extent.s.height += g_gtmenu_page_font_vmetrics[0] + g_gtmenu_page_font_vmetrics[1];
    return extent;
}
