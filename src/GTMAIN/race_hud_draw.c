extern char g_gtmain_car_slots[];
void draw_meter(int, int, int, char *);
void draw_race_status_banner(int ot, int y, void *context);
struct LapCounterCarSlot;
void draw_lap_counter(void *ot, int x, int y, struct LapCounterCarSlot *car);
#ifdef VERSION_US
void draw_player_race_position_us();
#elif defined(VERSION_EU)
void draw_player_race_position_eu();
#else
void draw_player_race_position();
#endif
void draw_course_map(int, int, int);

void draw_race_hud(int ot)
{
    char *p = g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(ot, 238, 158, p);
    draw_race_status_banner(ot, 68, p);
    draw_lap_counter((void *)ot, 16, 8, (struct LapCounterCarSlot *)p);
#else
    draw_meter(ot, 238, 150, p);
    draw_race_status_banner(ot, 68, p);
    draw_lap_counter((void *)ot, 16, 16, (struct LapCounterCarSlot *)p);
#endif
#ifdef VERSION_US
    draw_player_race_position_us(ot, p, 0);
#elif defined(VERSION_EU)
    draw_player_race_position_eu(ot, p, 0);
#else
    draw_player_race_position(ot, p, 0);
#endif
    draw_course_map(ot, 16, 144);
}
