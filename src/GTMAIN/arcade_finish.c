extern int replay_mode;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;
void sort_race_standings();
void record_player_positions();

enum {
    ARCADE_FIN_PHASE_START = 7
};

void arcade_finish(void)
{
    int fps;
    int v2;

    fps = frame_rate;
    v2 = replay_mode;
    *(short *)&g_gtmain_finish_phase = ARCADE_FIN_PHASE_START;
    g_gtmain_finish_phase_timer = (short)((fps << 3) - fps);
    if (v2 == 0) {
        sort_race_standings();
        record_player_positions();
    }
}
