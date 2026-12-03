#include "texture_sprite.h"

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
