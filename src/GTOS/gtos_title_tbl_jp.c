/* GTOS (Japan) title screen MDEC frame pointer tables and button VRAM rects (96 B). */

extern unsigned char k_gtos_title_bg_tile_00_jp[];
extern unsigned char k_gtos_title_bg_tile_01_jp[];
extern unsigned char k_gtos_title_bg_tile_02_jp[];
extern unsigned char k_gtos_title_bg_tile_03_jp[];
extern unsigned char k_gtos_title_bg_tile_04_jp[];
extern unsigned char k_gtos_title_bg_tile_05_jp[];
extern unsigned char k_gtos_title_bg_tile_06_jp[];
extern unsigned char k_gtos_title_bg_tile_07_jp[];
extern unsigned char k_gtos_title_bg_tile_08_jp[];
extern unsigned char k_gtos_title_bg_tile_09_jp[];
extern unsigned char k_gtos_title_bg_tile_10_jp[];
extern unsigned char k_gtos_title_bg_tile_11_jp[];
extern unsigned char k_gtos_title_btn_tile_00_jp[];
extern unsigned char k_gtos_title_btn_tile_01_jp[];
extern unsigned char k_gtos_title_btn_tile_02_jp[];
extern unsigned char k_gtos_title_btn_tile_03_jp[];

unsigned char *k_gtos_title_bg_frame_ptrs_jp[12] = {
    k_gtos_title_bg_tile_00_jp,
    k_gtos_title_bg_tile_01_jp,
    k_gtos_title_bg_tile_02_jp,
    k_gtos_title_bg_tile_03_jp,
    k_gtos_title_bg_tile_04_jp,
    k_gtos_title_bg_tile_05_jp,
    k_gtos_title_bg_tile_06_jp,
    k_gtos_title_bg_tile_07_jp,
    k_gtos_title_bg_tile_08_jp,
    k_gtos_title_bg_tile_09_jp,
    k_gtos_title_bg_tile_10_jp,
    k_gtos_title_bg_tile_11_jp,
};

unsigned char *k_gtos_title_btn_frame_ptrs_jp[4] = {
    k_gtos_title_btn_tile_00_jp,
    k_gtos_title_btn_tile_01_jp,
    k_gtos_title_btn_tile_02_jp,
    k_gtos_title_btn_tile_03_jp,
};

short g_gtos_title_btn_vram_rects_jp[4][4] = {
    { 180, 338, 336, 40 },
    { 516, 338, 336, 40 },
    { 180, 378, 336, 40 },
    { 516, 378, 336, 40 },
};

asm("\t.globl\tg_gtos_title_btn_vram_rects_y_jp\n"
    "g_gtos_title_btn_vram_rects_y_jp = g_gtos_title_btn_vram_rects_jp + 2\n");
