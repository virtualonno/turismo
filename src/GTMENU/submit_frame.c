#include "kanji_glyph_cache.h"
#include "gtmenu_internal.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "flush_menu_frames.h"
#include "menu_frame_step.h"
#include "submit_frame.h"

void gtmenu_submit_frame(void)
{
    int vram_cache;

    vram_cache = get_kanji_vram_cache();
    glyph_cache_flush((MenuGlyphCache *)vram_cache);
}


int gtmenu_main_loop(void)
{
    int exit_mask;

    menu_frame_step(1);
    disp_draw_ot(1);
    DrawSync(0);
    VSync(0);
    gtmenu_submit_frame();
    disp_draw_ot(1);
    DrawSync(0);
    if (g_gtmenu_exit_flags >= 0) {
        exit_mask = 0x80000000;
        do {
            pad_poll_all();
            menu_frame_step(0);
            VSync(0);
            disp_swap_buffers(0);
            disp_set_mask(1);
            gtmenu_submit_frame();
            disp_draw_ot(1);
        } while ((g_gtmenu_exit_flags & exit_mask) == 0);
    }
    flush_menu_frames();
    DrawSync(0);
    return 0;
}
