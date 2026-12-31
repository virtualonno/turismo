#include "font/font_glyph.h"
#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "audio/menu_sfx.h"
#include "../arcade_bonus.h"
#include "race/race_decls.h"
#include "clear_information.h"
#include "race/game_mode.h"
#include "../menu_command.h"
#include "input/menu_input.h"
#include "graphics/screen_rect.h"
#include "graphics/texture_sprite.h"
#include "../gtos_internal.h"
#include "../gtos_data_externs.h"

static char clear_information_selection[1];
static char clear_information_count[1];

#define SPRITE_25(uvclut, w, h) \
    { 25, (uvclut), (w), (h), ((unsigned int)(h) << 16) | (w) }

#if GT_LOCALE_WEST
static TextureSprite s_clear_hdr_sprite_jp_west = SPRITE_25(0x7c240000u, 128, 13);
TextureSprite k_gtos_clear_info_hdr_sprites[6] = {
    SPRITE_25(0x7c250080u, 128, 13),
    SPRITE_25(0x7c240000u, 128, 13),
    SPRITE_25(0x7c270d80u, 128, 13),
    SPRITE_25(0x7c641a00u, 128, 13),
    SPRITE_25(0x7c651a80u, 128, 13),
    SPRITE_25(0x7c662700u, 128, 13),
};
#else
TextureSprite k_gtos_clear_info_hdr_sprites[1] = {
    SPRITE_25(0x7c240000u, 128, 13),
};
#endif

TextureSprite k_gtos_clear_info_difficulty_sprites[3] = CLEAR_INFO_DIFFICULTY_SPRITES_INIT;
TextureSprite k_gtos_clear_info_card_badge_sprite = CLEAR_INFO_CARD_BADGE_SPRITE_INIT;
TextureSprite k_gtos_clear_info_locked_sprite = CLEAR_INFO_LOCKED_SPRITE_INIT;
TextureSprite k_gtos_clear_info_course_icon_sprites[8] = CLEAR_INFO_COURSE_ICON_SPRITES_INIT;


static void clear_info_draw_course_card(int ot, int x, int y, int fade, int idx)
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
        draw_rect_outline((unsigned int *)ot, (int *)&rect, ((unsigned char)tint) << 16);
    } else {
        unsigned char *bits;
        int halfFade;
        int dx;
        TextureSprite *spr;
        /* kept: loop-note wrapper preserves outer-loop register priority and frame layout under GCC 2.7.2. */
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
        draw_rect_outline((unsigned int *)ot, (int *)&rect, ((unsigned char)tint) << 16);
    }
}

/* Clear-information screen input: moves between its unlocked items and opens the
   Arcade Mode Ending Movie or GT Hi-Fi. */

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
                menu_play_sfx(MENU_SFX_CURSOR);
                if (++clear_information_selection[0] >= clear_information_count[0])
                    clear_information_selection[0] = 0;
            }
            if (buttons & 0x10) {
                menu_play_sfx(MENU_SFX_CURSOR);
                if (--clear_information_selection[0] < 0)
                    clear_information_selection[0] = clear_information_count[0] - 1;
            }
            buttons = pad->pressed;
            if (buttons & 0x6000) {
                switch (clear_information_selection[0]) {
                case 1:
                    menu_play_sfx(MENU_SFX_SELECT);
                    result = 3;
                    menu_stack_push((struct GTScreenDescriptor *)g_gtos_maker_select_screen);
                    arcade_set_screen_colors(GAME_MODE_HIFI);
                    goto done;
                case 0:
                    menu_play_sfx(MENU_SFX_SELECT);
                    g_gtos_menu_cmd.command = 2;
                    result = 3;
                    menu_stack_push(&g_gtos_exit_screen);
                    break;
                }
            }
        }
        if (buttons & 0x9000) {
            menu_play_sfx(MENU_SFX_BACK);
            result = 1;
        }
    }
done:
    return result;
}

static TextureSprite k_gtos_clear_info_bonus_sprites[4] = CLEAR_INFO_BONUS_SPRITES_INIT;



int clear_information_draw(int ot, int x, int y, int state, int fade)
{
    ScreenRect rect;
    int i;
    int count;
    int alpha;
    int color;
    char *str;
    int pos;

#if GT_LOCALE_WEST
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

    font_set_face(FONT_FACE_12);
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
    draw_rect_outline((unsigned int *)ot, (int *)&rect, (alpha & 0xff) << 16);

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
        ScreenRect t;
        t.x0 = x0;
        t.y0 = y0;
        t.x1 = x1;
        t.y1 = y1;
        rect = t;
    }
    draw_rect_outline((unsigned int *)ot, (int *)&rect, menu_palette_color(14, alpha >> 1));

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
    draw_rect_outline((unsigned int *)ot, (int *)&rect, menu_palette_color(4, alpha >> 1));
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
