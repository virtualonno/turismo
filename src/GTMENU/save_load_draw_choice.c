typedef struct {
    int a, b;
} SaveLoadOptionBox;

struct SaveLoadPulseState;
extern char g_gtmenu_saveload_opt_boxes[];
extern struct SaveLoadPulseState g_gtmenu_saveload_pulse_state;

struct PulseState;
void pulse_box(int ot, int box, struct PulseState *state);
int darken_box(int ot, int box, int level);

void save_load_draw_choice(int ot, int choice)
{
    pulse_box(ot, &((SaveLoadOptionBox *)g_gtmenu_saveload_opt_boxes)[choice], (struct PulseState *)&g_gtmenu_saveload_pulse_state);
    darken_box(ot, &((SaveLoadOptionBox *)g_gtmenu_saveload_opt_boxes)[choice ^ 1], 128);
}
