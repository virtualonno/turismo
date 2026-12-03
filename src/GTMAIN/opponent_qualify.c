#include "car_color.h"
#include "car_physics.h"
#include "gtmain_internal.h"

/* Bounded random draw returning a uniform index in [0, max). */
static __inline__ unsigned int CarPickupRandom(void *rng, int max)
{
    return (unsigned int)lcg_next(rng) % max;
}

void pick_opponent_cars(int *out, char **list, int count, void *rng, int excluded, char ***lists)
{
    char used[8];
    short idx[8];
    int n;
    int size;
    int i;
    int j;
    int k;
    int index;
    int ch;
    int value;
    int c0;
    int key;
    int v;
    int swapped;

    n = 5;
    c0 = *(unsigned char *)car_code_by_index(excluded);
    size = ptr_list_length((int *)list);
    if (count < 6)
        n = count;
    for (i = 0; i < n; i++) {
        if (lists) {
            list = lists[i];
            size = ptr_list_length((int *)list);
        }
        lcg_next(rng);
        j = 0;
        do {
            index = CarPickupRandom(rng, size);
            ch = *list[index];
            value = find_car_index_by_code((int)list[index]);
            if (value < 0) {
                value = 0;
                continue;
            }
            if (ch == (char)c0 || value == excluded)
                continue;
            for (k = 0; k < i; k++) {
                if (used[k] == ch || out[k] == value)
                    break;
            }
            if (k == i)
                break;
        } while (++j < 256);
        idx[i] = index;
        used[i] = ch;
        out[i] = value;
    }
    if (i < count) {
        j = 5;
        do {
            out[i] = out[CarPickupRandom(rng, j)];
        } while (++i < count);
    }
    for (i = 0; i < n; i++) {
        key = idx[i];
        v = out[i];
        for (j = i; j < n; j++) {
            if (idx[j] < key) {
                swapped = key;
                key = idx[j];
                idx[j] = swapped;
                swapped = v;
                v = out[j];
                out[j] = swapped;
            }
        }
        idx[i] = key;
        out[i] = v;
    }
}

void pick_opponent_car_colors(int *out, int *in, int count, void *rng, int excluded)
{
    char used[count];
    int i;

    for (i = 0; i < count; i++) {
        int key = in[i];
        int attempt = 0;
        int size = car_paint_count(key);
        struct CarColorTable *first = (struct CarColorTable *)car_color_table(key);
        int single = size < 2;
        int index;
        int ch;
        do {
            int raw;
            int j;
            index = CarPickupRandom(rng, size);
            raw = color_code(index, first);
            ch = car_color_group(raw);
            if (single)
                break;
            if (raw == '-' || ch == excluded)
                continue;
            for (j = 0; j < i; j++) {
                if (used[j] == ch)
                    break;
            }
            if (j == i)
                break;
        } while (++attempt < 256);
        used[i] = ch;
        out[i] = index;
    }
}

static void pack_opponent_entries(int *car_ids, int *colors, int count, int seed)
{
    int i;
    for (i = 0; i < count; i++) {
        g_gtmain_ai_car_packed_ids[i] = (car_ids[i] & 0x1ff) | ((colors[i] & 0x7f) << 9);
    }
    g_gtmain_race_rng_seed = seed;
}

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned int timer_seed_west(void);
#endif

void generate_opponent_lineup(int candidates, int count, int mode, int color_mode)
{
    int buf1[6];
    int buf2[6];
    int rng_state[2];
    int seed;
    clear_opponent_lineup();
    seed = g_gtmain_race_rng_seed;
    if (replay_mode == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        seed = timer_seed_west();
#else
        seed = *(volatile unsigned short *)0x1f801120;
#endif
    }
    rng_state[0] = seed;
    pick_opponent_cars(buf1, (char **)candidates, count, rng_state, mode, 0);
    pick_opponent_car_colors(buf2, buf1, count, rng_state, color_mode);
    pack_opponent_entries(buf1, buf2, count, seed);
}

/* Championship qualifying: computer cars' times spread in random pairs behind a base time. */

extern int g_gtmain_race_rng_seed;
extern short g_gtmain_total_entrant_slots;
extern char g_gtmain_car_slots[];

void generate_qualifying_times(int base_time)
{
    int seed;
    int *state = &seed;
    unsigned int interval;
    int count;
    int i;
    CarSlot *car;

    *state = g_gtmain_race_rng_seed;
    interval = (unsigned int)lcg_next(state) % 500;
    count = 0;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        if (!(car->flags & 1)) {
            car->finish_time = base_time + (unsigned int)lcg_next(state) % interval;
            if (!(count++ & 1)) {
                base_time += interval;
                interval = (unsigned int)lcg_next(state) % 1000 + 250;
            }
        }
    }
}
