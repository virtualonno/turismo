#include "car_list.h"
#include "gtmenu_internal.h"


#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
int credits_get(void);
void credits_set(int);
#endif

enum {
    PART_FIT_HAS_RACING_MOD = -5,
    PART_FIT_NEEDS_WEIGHT_STAGE3 = -4,
    PART_FIT_NEEDS_WEIGHT_STAGE2 = -3,
    PART_FIT_NEEDS_WEIGHT_STAGE1 = -2,
    PART_FIT_STORED = 0,
    PART_FIT_INSTALLED = 1
};

int buy_part(void)
{
#ifdef VERSION_US
    long long money = (long long)get_player_credits_us() * 100;
#else
    long long money = (long long)credits_get() * 100;
#endif
    int ret = 0;
    int price = part_get_price(g_gtmenu_tune_selected_part_ptr);

    if (money >= (long long)price) {
        int fit = part_install_purchased(g_gtmenu_tune_selected_part_ptr);
        if (fit == PART_FIT_STORED) {
            money -= price;
#ifdef VERSION_US
            set_player_credits_us((int)(money / 100));
#else
            credits_set((int)(money / 100));
#endif
            g_gtmenu_part_already_owned = 1;
        } else if (fit == PART_FIT_INSTALLED) {
            money -= price;
#ifdef VERSION_US
            set_player_credits_us((int)(money / 100));
#else
            credits_set((int)(money / 100));
#endif
            ret = 1;
            g_gtmenu_part_already_owned = 1;
        } else {
            switch (fit) {
            case PART_FIT_NEEDS_WEIGHT_STAGE1:
                ret = 4;
                break;
            case PART_FIT_NEEDS_WEIGHT_STAGE2:
                ret = 5;
                break;
            case PART_FIT_NEEDS_WEIGHT_STAGE3:
                ret = 6;
                break;
            case PART_FIT_HAS_RACING_MOD:
                ret = 7;
                break;
            default:
                ret = 8;
                break;
            }
        }
    } else {
        ret = 2;
    }
    return ret;
}
