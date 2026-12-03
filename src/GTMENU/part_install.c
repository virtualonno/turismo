#include "car_list.h"
#include "gtmenu_internal.h"
#include "car_setup.h"

void *garage_get_car(int);
int garage_get_current_car(void);
int part_weight_stage(short);
#if defined(VERSION_US)
int get_racing_mod_color_us(void);
#define GET_RACING_MOD_COLOR get_racing_mod_color_us
#elif defined(VERSION_EU)
int get_racing_mod_color_eu(void);
#define GET_RACING_MOD_COLOR get_racing_mod_color_eu
#else
int get_racing_mod_color(void);
#define GET_RACING_MOD_COLOR get_racing_mod_color
#endif
void set_part_settings(TuneCar *settings, int table, void *data);

int part_install_purchased(CarListItem *part)
{
    int res = 0;
    char *inv = g_gtmenu_owned_parts_bitfield;
    unsigned short *car = (unsigned short *)garage_get_car(garage_get_current_car());

    switch (part->list_type) {
    case PART_TABLE_PORT_POLISH:
        if (car[0x0f] != 0) {
            return -1;
        }
        car[0x0f] = part->index + 1;
        set_part_settings(car, part->list_type, part->entry.part);
        res = 1;
        break;
    case PART_TABLE_DISPLACEMENT:
        if (car[0x08] != 0) {
            return -1;
        }
        car[0x08] = part->index + 1;
        set_part_settings(car, part->list_type, part->entry.part);
        res = 1;
        break;
    case PART_TABLE_ENGINE_BALANCE:
        if (car[0x02] != 0) {
            return -1;
        }
        car[0x02] = part->index + 1;
        set_part_settings(car, part->list_type, part->entry.part);
        res = 1;
        break;
    case PART_TABLE_WEIGHT_RED:
        {
            int stage = part->entry.part[1];
            int cur_stage = part_weight_stage((short)(car[0x0c] - 1)) - 1;

            if (car[0x11] != 0) {
                return -5;
            }
            if (car[0x0c] != 0) {
                if (stage == 2 && cur_stage == 0) {
                    return -3;
                }
                if (cur_stage >= stage) {
                    return -1;
                }
            } else {
                if (stage == 2) {
                    return -3;
                }
                if (stage == 1) {
                    return -2;
                }
            }
            car[0x0c] = part->index + 1;
            set_part_settings(car, part->list_type, part->entry.part);
            res = 1;
        }
        break;
    case PART_TABLE_RACING_MOD:
        if (car[0x11] != 0) {
            return -1;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        if (part_weight_stage((short)(car[0x0c] - 1)) < 3) {
            return -4;
        }
#endif
        car[0x11] = part->index + 1;
        car[0] = (car[0] & 0xfff) | (GET_RACING_MOD_COLOR() << 12);
        res = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        car[0x0c] = 0;
        set_part_settings(car, part->list_type, part->entry.part);
#else
        set_part_settings(car, part->list_type, part->entry.part);
        car[0x0c] = 0;
#endif
        break;
    default:
        if (((((unsigned char *)car_part_slot_ptr(inv, part->list_type))[part->index >> 3] >> (part->index & 7)) & 1) != 0) {
            return -1;
        }
        break;
    }

    {
        unsigned char *bits = (unsigned char *)car_part_slot_ptr(inv, part->list_type);
        bits[part->index >> 3] |= 1 << (part->index & 7);
    }
    return res;
}
