#include "arcade_bonus.h"
#include "arcade_unlock.h"
#include "clear_information.h"
#include "game_mode.h"
#include "menu_command.h"
#include "menu_input.h"
#include "screen_rect.h"
#include "texture_sprite.h"
#include "gtos_internal.h"

#define SPRITE_25(uvclut, w, h) \
    { 25, 0, (uvclut), (w), (h), ((unsigned int)(h) << 16) | (w) }

#if defined(VERSION_US) || defined(VERSION_EU)
static TextureSprite s_clear_hdr_sprites_west[7] = {
    SPRITE_25(0x7c240000u, 128, 13),
    SPRITE_25(0x7c250080u, 128, 13),
    SPRITE_25(0x7c240000u, 128, 13),
    SPRITE_25(0x7c270d80u, 128, 13),
    SPRITE_25(0x7c641a00u, 128, 13),
    SPRITE_25(0x7c651a80u, 128, 13),
    SPRITE_25(0x7c662700u, 128, 13),
};
asm("\t.globl\tk_gtos_clear_info_hdr_sprites\nk_gtos_clear_info_hdr_sprites = s_clear_hdr_sprites_west + 16\n");
#else
static TextureSprite s_clear_hdr_sprites_jp[1] = {
    SPRITE_25(0x7c240000u, 128, 13),
};
asm("\t.globl\tk_gtos_clear_info_hdr_sprites\nk_gtos_clear_info_hdr_sprites = s_clear_hdr_sprites_jp\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite k_gtos_clear_info_difficulty_sprites[3] = {
    SPRITE_25(0x7ca42790u, 16, 16),
    SPRITE_25(0x7ca527a0u, 16, 16),
    SPRITE_25(0x7c672780u, 16, 16),
};
TextureSprite k_gtos_clear_info_card_badge_sprite = SPRITE_25(0x7ca627b0u, 48, 12);
TextureSprite k_gtos_clear_info_locked_sprite = SPRITE_25(0x7ca727e0u, 24, 32);
TextureSprite k_gtos_clear_info_course_icon_sprites[8] = {
    SPRITE_25(0x7ce43400u, 56, 24),
    SPRITE_25(0x7ce53438u, 56, 24),
    SPRITE_25(0x7ce63770u, 56, 24),
    SPRITE_25(0x7ce737a8u, 56, 24),
    SPRITE_25(0x7d244c00u, 56, 24),
    SPRITE_25(0x7d254c38u, 56, 24),
    SPRITE_25(0x7d264f70u, 56, 24),
    SPRITE_25(0x7d274fa8u, 56, 24),
};
#else
TextureSprite k_gtos_clear_info_difficulty_sprites[3] = {
    SPRITE_25(0x7c260090u, 16, 16),
    SPRITE_25(0x7c2700a0u, 16, 16),
    SPRITE_25(0x7c250080u, 16, 16),
};
TextureSprite k_gtos_clear_info_card_badge_sprite = SPRITE_25(0x7c6400b0u, 48, 12);
TextureSprite k_gtos_clear_info_locked_sprite = SPRITE_25(0x7c6500e0u, 24, 32);
TextureSprite k_gtos_clear_info_course_icon_sprites[8] = {
    SPRITE_25(0x7c660d00u, 56, 24),
    SPRITE_25(0x7c670d38u, 56, 24),
    SPRITE_25(0x7ca41070u, 56, 24),
    SPRITE_25(0x7ca510a8u, 56, 24),
    SPRITE_25(0x7ca62500u, 56, 24),
    SPRITE_25(0x7ca72538u, 56, 24),
    SPRITE_25(0x7ce42870u, 56, 24),
    SPRITE_25(0x7ce528a8u, 56, 24),
};
#endif
extern unsigned char g_gtos_arcade_clear_badges[][4];

void draw_sprite(TextureSprite *, unsigned int *, int, int, int);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

void clear_info_draw_course_card(int ot, int x, int y, int fade, int idx)
{
    ScreenRect rect;
    ScreenRect coords;
    short rx1 = x + 63;
    short ry1 = y + 47;
    int i, j;
    int tint;

    coords.x0 = x;
    coords.y0 = y;
    coords.x1 = rx1;
    coords.y1 = ry1;
    rect = coords;

    if (arcade_entry_unlocked(idx) == 0) {
        draw_sprite(&k_gtos_clear_info_locked_sprite, (unsigned int *)ot, x + 20, y + 8, fade >> 1);
        tint = fade >> 2;
        draw_rect_outline((void *)ot, (int *)&rect, ((unsigned char)tint) << 16);
    } else {
        unsigned char *bits;
        int halfFade;
        int dx;
        TextureSprite *spr;
        do {
            i = 0;
            bits = g_gtos_arcade_clear_badges[idx];
            dx = 8;
            spr = k_gtos_clear_info_difficulty_sprites;
        nextColumn:
            {
                unsigned char *column = bits + i;
                j = 2;
                halfFade = fade >> 1;
                do {
                    if ((*column >> j) & 1) {
                        draw_sprite(&spr[j], (unsigned int *)ot, x + dx, y + 4, halfFade);
                    }
                    --j;
                } while (j >= 0);
            }
            ++i;
            dx += 16;
            if (i < 3) goto nextColumn;
        } while (0);
        {
            int spriteFade = fade >> 1;
            TextureSprite *icons;
            draw_sprite(&k_gtos_clear_info_card_badge_sprite, (unsigned int *)ot, x + 8, y + 6, spriteFade);
            icons = k_gtos_clear_info_course_icon_sprites;
            draw_sprite(&icons[idx], (unsigned int *)ot, x + 4, y + 20, spriteFade);
        }
        tint = fade;
        draw_rect_outline((void *)ot, (int *)&rect, ((unsigned char)tint) << 16);
    }
}

/* Clear-information screen input: moves between its unlocked items and opens the
   Arcade Mode Ending Movie or GT Hi-Fi. */


extern struct GTScreenDescriptor g_gtos_exit_screen;
void menu_play_sfx(int index);
void arcade_set_screen_colors(int);
void arcade_xa_poll(void);

int clear_information_update(void)
{
    struct InputState *pad = (struct InputState *)g_gtos_active_menu_ctx;
    int result;
    unsigned short buttons;

    arcade_xa_poll();
    result = 0;
    if (pad->active != 0) {
        buttons = pad->pressed | pad->repeated;
        if (clear_information_count[0] > 0) {
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++clear_information_selection[0] >= clear_information_count[0])
                    clear_information_selection[0] = 0;
            }
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--clear_information_selection[0] < 0)
                    clear_information_selection[0] = clear_information_count[0] - 1;
            }
            buttons = pad->pressed;
            if (buttons & 0x6000) {
                switch (clear_information_selection[0]) {
                case 1:
                    menu_play_sfx(4);
                    result = 3;
                    menu_stack_push((struct GTScreenDescriptor *)g_gtos_maker_select_screen);
                    arcade_set_screen_colors(GAME_MODE_HIFI);
                    goto done;
                case 0:
                    menu_play_sfx(4);
                    g_gtos_menu_cmd.command = 2;
                    result = 3;
                    menu_stack_push(&g_gtos_exit_screen);
                    break;
                }
            }
        }
        if (buttons & 0x9000) {
            menu_play_sfx(2);
            result = 1;
        }
    }
done:
    return result;
}


extern char k_gtos_jp_bonus_locked_qmark_str[];
extern TextureSprite k_gtos_clear_info_hdr_sprites[];
#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite k_gtos_clear_info_bonus_sprites[4] = {
    SPRITE_25(0x7d646400u, 56, 24),
    SPRITE_25(0x7d656438u, 56, 24),
    SPRITE_25(0x7d666770u, 56, 24),
    SPRITE_25(0x7d6767a8u, 56, 24),
};
#else
TextureSprite k_gtos_clear_info_bonus_sprites[4] = {
    SPRITE_25(0x7ce73d38u, 56, 24),
    SPRITE_25(0x7ce63d00u, 56, 24),
    SPRITE_25(0x7d244070u, 56, 24),
    SPRITE_25(0x7d2540a8u, 56, 24),
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtos_us_selected_language;
#endif

int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_color(int scale);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);

extern char k_gtos_jp_bonus_ending_movie_label[];
extern char k_gtos_jp_bonus_gt_hifi_label[];

int clear_information_draw(int ot, int x, int y, int state, int fade)
{
    ScreenRect rect;
    int i;
    int count;
    int alpha;
    int color;
    char *str;
    int pos;

#if defined(VERSION_US) || defined(VERSION_EU)
    draw_sprite(&k_gtos_clear_info_hdr_sprites[g_gtos_us_selected_language], (unsigned int *)ot, x + 96, y + 49, fade >> 1);
#else
    draw_sprite(k_gtos_clear_info_hdr_sprites, (unsigned int *)ot, x + 96, y + 49, fade >> 1);
#endif
    for (i = 0; i < 8; i++) {
        int dy = 62;
        if (i >= 4) {
            dy = 112;
        }
        pos = (i & 3) * 72 + 20;
        clear_info_draw_course_card(ot, x + pos, y + dy, fade, i);
    }

    font_set_face(2);
    font_set_mode(0);

    count = arcade_bonus_maker_count();
    alpha = fade;
    if (count == 0) {
        int dx;
        font_set_tint(menu_gray_color(alpha >> 2));
        str = k_gtos_jp_bonus_locked_qmark_str;
        dx = (font_text_width_spaced(2, str, 0) >> 1) - 160;
        draw_spaced_text(ot + 4, x - dx, y + 162, (int)str, 0);
        alpha >>= 1;
    } else {
        for (i = 0; i < count; i++) {
            int base_x = x + 24;
            draw_sprite(&k_gtos_clear_info_bonus_sprites[i], (unsigned int *)(ot + 4), (i & 3) * 72 + base_x, y + 159, alpha >> 1);
        }
    }

    {
        short x0 = x + 20;
        short y0 = (pos = y + 162);
        short x1 = x + 299;
        short y1 = y + 179;
        ScreenRect t = { x0, y0, x1, y1 };
        rect = t;
    }
    draw_rect_outline((void *)ot, (int *)&rect, (alpha & 0xff) << 16);

    alpha = fade;
    if (arcade_ending_unlocked() == 1) {
        if (clear_information_selection[0] == 0) {
            color = menu_pulse_color(alpha >> 1);
        } else {
            color = menu_gray_color(alpha >> 1);
        }
        str = k_gtos_jp_bonus_ending_movie_label;
    } else {
        color = menu_gray_color(alpha >> 2);
        str = k_gtos_jp_bonus_locked_qmark_str;
        alpha >>= 1;
    }
    font_set_tint(color);
    {
        int dx = (font_text_width_spaced(2, str, 0) >> 1) - 160;
        draw_spaced_text(ot + 4, x - dx, y + 182, (int)str, 0);
    }

    {
        short x0 = x + 20;
        short y0 = y + 182;
        short x1 = x + 299;
        short y1 = y + 199;
        ScreenRect t = { x0, y0, x1, y1 };
        rect = t;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int table;
        /* kept: raises ot global-alloc priority above hoisted alpha >> 1 so ot stays in $s6 */
        do {
            table = ot;
        } while (0);
        draw_rect_outline((void *)table, (int *)&rect, menu_palette_color(14, alpha >> 1));
    }
#else
    draw_rect_outline((void *)ot, (int *)&rect, menu_palette_color(14, alpha >> 1));
#endif

    alpha = fade;
    if (arcade_hifi_unlocked() == 1) {
        if (clear_information_selection[0] == 1) {
            color = menu_pulse_color(alpha >> 1);
        } else {
            color = menu_gray_color(alpha >> 1);
        }
        str = k_gtos_jp_bonus_gt_hifi_label;
    } else {
        color = menu_gray_color(alpha >> 2);
        str = k_gtos_jp_bonus_locked_qmark_str;
        alpha >>= 1;
    }
    font_set_tint(color);
    {
        int dx = (font_text_width_spaced(2, str, 0) >> 1) - 160;
        draw_spaced_text(ot + 4, x - dx, y + 202, (int)str, 0);
    }

    {
        short x0 = x + 20;
        short y0 = y + 202;
        short x1 = x + 299;
        short y1 = y + 219;
        ScreenRect t = { x0, y0, x1, y1 };
        rect = t;
    }
    draw_rect_outline((void *)ot, (int *)&rect, menu_palette_color(4, alpha >> 1));
    return 0;
}
#undef SPRITE_25

/* Clear-information screen entry: lists the Arcade Mode Ending Movie and GT Hi-Fi items
   that the arcade results have unlocked. */


int clear_information_enter(void)
{
    clear_information_selection[0] = -1;
    clear_information_count[0] = 0;
    if (arcade_ending_unlocked() == 1) {
        clear_information_selection[0] = 0;
        clear_information_count[0] = 1;
    }
    if (arcade_hifi_unlocked() == 1) {
        clear_information_selection[0] = 1;
        clear_information_count[0] = 2;
    }
    return 0;
}
