#include "gtmain_internal.h"
#include "gt_crt.h"

char *alloc_smoke_particle(void)
{
    int base, bit;
    if (frame_rate_mode < 2) {
        return 0;
    }
    for (base = 0; base < 128; base += 32) {
        int mask = g_gtmain_flare_alloc_bitmap[base >> 5];
        for (bit = 0; bit < 32; bit++) {
            if (((mask >> bit) & 1) == 0) {
                g_gtmain_flare_alloc_bitmap[base >> 5] = mask | (1 << bit);
                return g_gtmain_flare_pool + ((base + bit) << 5);
            }
        }
    }
    return 0;
}

struct SmokeParticleInitState {
    int f0;
    int f4;
    int f8;
    int pad[3];
    short f18;
    short f1a;
    short f1c;
    short f1e;
};

void init_smoke_particle(struct SmokeParticleInitState *particle)
{
    int c0;
    int c1;
    crt_memset(particle, 0, 32);
    c0 = 0x7fc00080;
    c1 = 0x0026008f;
    particle->f8 = 0x0f8f0f80;
    particle->f18 = 16;
    particle->f1a = 17;
    particle->f1e = 4095;
    particle->f0 = c0;
    particle->f4 = c1;
    particle->f1c = 137;
}
