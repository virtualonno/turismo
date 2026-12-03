#include <strings.h>
#include "gt_crt.h"
#include "gt_render.h"
#include "menu_font.h"
#include "gtmenu_internal.h"

extern short g_gtmenu_ascii_font_id;
int menu_font_line_height(int font_id);
int measure_kerned_string(MenuFont *font, char *str);

int menu_font_measure_text(int unused_mode, char *text)
{
    char buf[2048];
    unsigned char *font = g_gtmenu_ascii_font_state;
    int total = 0;
    int mode = 0;
    int half;
    int k;

    half = menu_font_line_height(g_gtmenu_ascii_font_id) / 2;
    if (text == 0) {
        return 0;
    }
    for (k = 0; *text != 0; k++, text++) {
        unsigned char c = *text;
        if ((unsigned int)(c - 0x80) < 0x18) {
            if (mode == 0) {
                buf[k] = 0;
                total += measure_kerned_string(font, buf);
                mode = 1;
                k = 0;
            }
            buf[k++] = *text++;
            buf[k] = *text;
        } else {
            if (mode != 0) {
                buf[k] = 0;
                total += strlen(buf) * half;
                mode = 0;
                k = 0;
            }
            buf[k] = *text;
        }
    }
    buf[k] = 0;
    if (mode != 0) {
        total += strlen(buf) * half;
    } else {
        total += measure_kerned_string(font, buf);
    }
    return total;
}

/* Lookup of a 16-bit character code in a 0xFFFF-terminated code table. */
int find_char_code(unsigned short *table, unsigned short code)
{
    int res = 0;
    int i = 0;

    do {
        if (table[i] == 0xffff) {
            res = -1;
        } else if (table[i] == code) {
            res = i + 1;
        }
        i++;
    } while (res == 0);
    return res;
}

/* Adds a draw-mode packet selecting a font's texture page to an ordering table. */

void font_add_tpage(MenuFont *font, unsigned int *ot)
{
    unsigned int stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = font->tpage | (stat & 0x200) | 0xe1000000;
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link = (unsigned int)p << 8;
    unsigned int ot_next;

    g_gpu_pkt_ptr = p + 2;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    ((unsigned char *)p)[3] = 1;
    p[1] = cmd;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern unsigned short k_gtmenu_jp_sjis_char_table[];
extern MenuFont g_gtmenu_kanji_font_state;
int find_char_code(unsigned short *table, unsigned short code);
#endif

extern unsigned char g_gtmenu_ascii_font_state[];
extern unsigned int *g_gpu_pkt_ptr;

void menu_font_draw_text(int ot, int x, int y, char *str_in)
{
    unsigned char *str = (unsigned char *)str_in;
#if defined(VERSION_US) || defined(VERSION_EU)
    MenuFont *f = (MenuFont *)g_gtmenu_ascii_font_state;
    unsigned int ch = *str;

    while (ch != 0) {
        MenuFontGlyphWords *glyph;
        unsigned int **kern;
        int color;
        unsigned short clut;
        unsigned int w0, w1, gh;
        unsigned int next;

        ch &= 0xff;
        glyph = &((MenuFontGlyphWords *)f->glyphs)[ch];
        kern = f->kerns;
        color = f->color;
        clut = f->clut;
        w0 = glyph->uvSize;
        w1 = glyph->offset;
        gh = w0 >> 24;
        if (gh != 0) {
            unsigned int gw = (w0 >> 16) & 0xff;
            unsigned int *p = g_gpu_pkt_ptr;
            int gy;
            unsigned int ot_next, p8;
            g_gpu_pkt_ptr = p + 5;
            gy = y + ((w1 >> 8) & 0xff) - 4;
            p8 = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(p8), "r"(ot) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
            ((unsigned char *)p)[3] = 4;
            p[1] = color;
            ((short *)p)[4] = x;
            ((short *)p)[5] = gy;
            ((short *)p)[8] = gw;
            ((short *)p)[9] = gh;
            ((short *)p)[6] = w0;
            ((short *)p)[7] = clut;
        }
        str++;
        next = *str;
        if (next - 0x80 < 0x18) {
            int x1 = x + 1;
            x = x1 + ((w1 >> 16) & 0xff);
        } else if (ch < 0x80) {
            unsigned int word_idx = next >> 3;
            unsigned int bit_idx = next & 7;
            unsigned int k = (kern[ch][word_idx] >> (bit_idx << 2)) & 0xf;
            int x1 = x + 1;
            x = x1 + (((w1 >> 16) & 0xff) - k);
            if ((ch | 0x20) == 'p' && *(signed char *)str == '.') {
                x += 6;
            }
        } else {
            x++;
            x += (w1 >> 16) & 0xff;
        }
        ch = next;
    }
    font_add_tpage(f, (unsigned int *)ot);
#else
    MenuFont *f = (MenuFont *)g_gtmenu_ascii_font_state;
    int is_kanji = 0;
    int page_x = (g_gtmenu_kanji_font_state.tpage & 0xf) << 6;
    unsigned int ch = *str;

    if (ch != 0) {
        int clut_row0 = page_x >> 4;
        int clut_row1 = clut_row0 | 0x40;
        do {
            MenuFontGlyphWords *glyph;
            unsigned int **kern;
            int color;
            unsigned short clut;
            unsigned int w0, w1, gh;
            int next;

            if (ch == '_') {
                ch = ' ';
            }
            if (ch - 0x80 < 0x18) {
                if (!is_kanji) {
                    font_add_tpage(f, (unsigned int *)ot);
                    f = &g_gtmenu_kanji_font_state;
                    is_kanji = 1;
                }
                str++;
            }
            if (ch == 0x83) {
                f->clut = clut_row1;
                f->glyphs = k_gtmenu_font3_glyphs;
                ch = (*str | 0x8300) - 0x833f;
                if (ch >= 0x40) {
                    ch--;
                }
            } else if (ch - 0x80 < 0x18) {
                f->clut = clut_row0;
                f->glyphs = k_gtmenu_font2_glyphs;
                { unsigned int lo = *str; ch = find_char_code(k_gtmenu_jp_sjis_char_table, ((ch << 8) & 0xff00) | lo); }
            } else if (is_kanji) {
                font_add_tpage(f, (unsigned int *)ot);
                f = (MenuFont *)g_gtmenu_ascii_font_state;
                is_kanji = 0;
            }

            glyph = &((MenuFontGlyphWords *)f->glyphs)[ch];
            kern = f->kerns;
            color = f->color;
            clut = f->clut;
            w0 = glyph->uvSize;
            w1 = glyph->offset;
            gh = w0 >> 24;
            if (gh != 0) {
                unsigned int gw = (w0 >> 16) & 0xff;
                int gy = y + ((w1 >> 8) & 0xff);
                unsigned int *p = g_gpu_pkt_ptr;
                unsigned int ot_next;
                unsigned int sh = (unsigned int)p << 8;
                g_gpu_pkt_ptr = p + 5;
                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
                __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
                ((unsigned char *)p)[3] = 4;
                p[1] = color;
                ((short *)p)[4] = x;
                ((short *)p)[5] = gy;
                ((short *)p)[8] = gw;
                ((short *)p)[9] = gh;
                ((short *)p)[6] = w0;
                ((short *)p)[7] = clut;
            }
            str++;
            next = *str;
            if ((unsigned int)(next - 0x80) < 0x18) {
                x++;
                x += (w1 >> 16) & 0xff;
            } else if (ch < 0x80) {
                int word_idx = next >> 3;
                int bit_idx;
                int k;
                x++;
                bit_idx = next & 7;
                k = (kern[ch][word_idx] >> (bit_idx << 2)) & 0xf;
                x += ((w1 >> 16) & 0xff) - k;
                if ((ch | 0x20) == 'p' && *(signed char *)str == '.') {
                    x += 6;
                }
            } else {
                x++;
                x += (w1 >> 16) & 0xff;
            }
            ch = next;
        } while (ch != 0);
    }
    font_add_tpage(f, (unsigned int *)ot);
#endif
}

/* Prints a string with the menu font from a pen position. */

int menu_font_draw_char(int ch);

static void menu_font_draw_simple(void *ot, int x, int y, char *str)
{
    int c;

    ((MenuFont *)g_gtmenu_ascii_font_state)->x = x;
    ((MenuFont *)g_gtmenu_ascii_font_state)->y = y;
    ((MenuFont *)g_gtmenu_ascii_font_state)->cursor = 0;
    ((MenuFont *)g_gtmenu_ascii_font_state)->ot = ot;
    c = *str;
    if (c != 0) {
        do {
            ++str;
            menu_font_draw_char(c);
            c = *str;
        } while (c != 0);
    }
}

/* Loads the two menu font texture pages and selects fonts 0 and 2. */

extern char k_gtmenu_font_atlas01_data[];
extern char k_gtmenu_font_atlas23_data[];
extern MenuFont g_gtmenu_kanji_font_state;
void load_packed_tpage_tex(MenuFontPage *font, unsigned int page, void *src);

void load_menu_fonts(int page)
{
    load_packed_tpage_tex((MenuFontPage *)&g_gtmenu_ascii_font_state, page, k_gtmenu_font_atlas01_data);
    menu_font_select(MENU_FONT_16);
    load_packed_tpage_tex((MenuFontPage *)&g_gtmenu_kanji_font_state, page + 1, k_gtmenu_font_atlas23_data);
    menu_font_select(MENU_FONT_20);
}

/* Prints an amount with thousands commas at a pen position, aligned on x. */

void font_print_amount(void *ot, int x, int y, int align, long long amount)
{
    char raw[128];
    char formatted[128];
    unsigned char *p;
    unsigned int c;
    MenuFont *font;

#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(raw, "%Ld", amount / 100);
#else
    crt_sprintf_gtos_alias(raw, "%Ld", amount);
#endif
    insert_commas(formatted, raw);
    font = &g_gtmenu_ascii_font_state;
    if (align == 1) {
        x -= menu_font_amount_width(font->id, formatted);
    } else if (align == 2) {
        x -= menu_font_amount_width(font->id, formatted) / 2;
    }
    font->x = x;
    font->y = y;
    font->cursor = 0;
    font->ot = ot;
    p = (unsigned char *)formatted;
    while ((c = *p) != 0) {
        if (c == ',') {
            font->cursor -= 6;
            menu_font_draw_amount_char(',');
        } else {
            menu_font_draw_amount_char((char)c);
        }
        p++;
    }
}

/* Queues VRAM-to-VRAM copies of one field's lines from x 832 to x 0, 192 wide. */

static void vram_copy_interlaced_field(void *ot)
{
    int y;
    int field;
    DrMovePrim *p;

    /* GPUSTAT bit 31: odd line of an interlaced frame */
    field = ((*(volatile unsigned int *)0x1f801814) >> 31) ^ 1;
    for (y = 0; y < 256; y += 2) {
        p = g_gpu_pkt_ptr;
        g_gpu_pkt_ptr = p + 1;
        ADD_PRIM(ot, p);
        p->y0 = y + field;
        p->y1 = y + field;
        p->len = 4;
        p->code = 0x80000000U;
        p->x0 = 832;
        p->x1 = 0;
        p->w = 192;
        p->h = 1;
    }
}

/* Thousands separators for the menus' decimal amounts. */

int insert_commas(char *dst, char *src)
{
    int len;
    int digits;
    int commas;
    int ret;
    int dst_i;
    int src_i;
    int i;

    if (src == 0) {
        return -1;
    }
    len = strlen(src);
    digits = len;
    if (src[0] == '-') {
        digits = len - 1;
    }
    if (digits < 4) {
        crt_strcpy(dst, src);
        return 0;
    }
    commas = digits / 3;
    if (digits % 3 == 0) {
        commas--;
    }
    ret = commas;
    dst_i = len + ret;
    src_i = len;
    dst[dst_i] = 0;
    for (i = 0; i < len + 1; i++) {
        dst[dst_i--] = src[src_i--];
        if (i != 0 && commas != 0 && (i % 3) == 0) {
            dst[dst_i--] = ',';
            commas--;
        }
    }
    return ret;
}
