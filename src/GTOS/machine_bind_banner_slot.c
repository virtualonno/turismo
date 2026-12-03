#include "texture_sprite.h"
#include "gtos_internal.h"

struct BannerSlot {
    int before_sprite_padding;
    char *sprite;
    int after_sprite_padding;
};

extern TextureSprite g_gtos_car_banner_sprites[];

void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner)
{
    char (*banners)[16];

    slots[slot].sprite = (banners = g_gtos_car_banner_sprites, banners[banner]);
    flags[slot * 4] = 0;
}

extern unsigned char g_gtos_arcade_car_spec_stats_base[];

void machine_init_maker_stats(unsigned char *dst, int maker)
{
    int i = 0;
    unsigned char *q = dst + 3;
    unsigned char *src = &g_gtos_arcade_car_spec_stats_base[maker * 40];
    do {
        *dst = 0;
        q[-2] = src[-2];
        dst += 4;
        q[-1] = src[-1];
        i++;
        q[0] = src[0];
        src += 10;
        q += 4;
    } while (i < 4);
}
