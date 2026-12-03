typedef struct {
    int before_purse_padding;
    int *purse;
    int after_purse_padding[2];
    int *prizes;
    int tail_padding;
} PrizeTable;

extern PrizeTable g_gtmain_champ_event_table[];
extern int g_gtmain_champ_overall_place;
extern int next_exe;
extern int g_gtmain_player_credits;
extern unsigned char g_gtmain_active_series_or_license_class;
int garage_add_car(char *name);
void prize_result_menu(int prize_kind, int finish_place, int credit_amount, int total_credits, int prize_flags);

typedef struct {
    int credits;
    char before_best_padding[0x4064];
    union {
        unsigned char places[4];
        unsigned int word;
    } best;
} RaceResults;

static inline int award_prize(int *prizes)
{
    int count;
#ifdef VERSION_WEST
    unsigned int timer_seed_west(void);
#endif

    if (prizes == 0)
        return 0;
    for (count = 0; prizes[count] != 0; count++)
        ;
    if (count == 0)
        return 0;
#ifdef VERSION_WEST
    return garage_add_car((char *)prizes[timer_seed_west() % count]);
#else
    return garage_add_car(prizes[*(volatile unsigned short *)0x1f801120 % count]);
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_is_single_race_flag;
extern char g_gtmain_player_finish_rank;
#endif

void award_race_prize(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int idx;
    int place;
#else
    unsigned int idx = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    int place = *(char *)&g_gtmain_champ_overall_place;
#endif
    int amount = 0;
    int flags = 0;
    RaceResults *state = (RaceResults *)&g_gtmain_player_credits;
    PrizeTable *event;
    int *purse;
    int total;
    int best;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(char *)&g_gtmain_is_single_race_flag == 0)
        place = *(char *)&g_gtmain_champ_overall_place;
    else
        place = g_gtmain_player_finish_rank;
    idx = *(unsigned char *)&g_gtmain_active_series_or_license_class;
#endif
    event = &((PrizeTable *)g_gtmain_champ_event_table)[idx];
    purse = event->purse;
    if (place == 0) {
        int *prizes = event->prizes;
        amount = purse[7];
        flags |= 1;
        if (award_prize(prizes))
            flags |= 2;
    }
    {
        int credits = g_gtmain_player_credits;
        total = credits + amount;
    }
    if (total >= 2000000000) {
        amount += 2000000000;
        amount -= total;
        total = 2000000000;
    }
    g_gtmain_player_credits = total;
    if (amount != 0)
        prize_result_menu(1, place, amount, total, flags);

    best = state->best.places[*(unsigned char *)(int *)&g_gtmain_active_series_or_license_class];
    if (best == 0 || place + 1 < best)
        best = place + 1;
    state->best.places[*(unsigned char *)(int *)&g_gtmain_active_series_or_license_class] = best;
    if ((state->best.word & 0xffffff) == 0x10101 && place == 0 && *(unsigned char *)(int *)&g_gtmain_active_series_or_license_class == 3)
        next_exe = (int)"gtend.exe";
}
