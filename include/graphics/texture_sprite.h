#ifndef TEXTURE_SPRITE_H
#define TEXTURE_SPRITE_H

/* uvclut: u in bits 0-7, v in 8-15, CLUT in 16-31; wh: (h << 16) | w */
typedef struct TextureSprite {
    short tpage;
    unsigned int uvclut;
    unsigned short w;
    unsigned short h;
    unsigned int wh;
} TextureSprite;

/* The POLY_FT4 packet draw_sprite_scaled builds, written a word at a time. */
struct PolyFT4 {
    unsigned int tag;
    unsigned int code;
    short x0, y0;
    unsigned int uv0;
    short x1, y1;
    unsigned int uv1;
    short x2, y2;
    unsigned int uv2;
    short x3, y3;
    unsigned int uv3;
};

extern TextureSprite g_gtos_car_spinner_sprite;
extern TextureSprite g_gtos_arcade_mode_banner_sprs[];
extern TextureSprite g_gtos_arcade_drivetrain_sprites[4];
extern TextureSprite g_gtos_arcade_maker_logo_sprites[];

typedef struct {
    unsigned char used;
    unsigned char tpage;
    unsigned char pad_02[6];
    unsigned int wh;
    unsigned int uv;
} IconInfo;

extern IconInfo k_gtos_frontend_icon_table[];

void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);

#endif
