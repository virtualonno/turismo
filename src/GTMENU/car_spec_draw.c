#include "car_db.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "rotary_car.h"
/* Car-spec page: the car's name, the page box, then the page's spec text. */

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) CarNameRect;

#ifdef VERSION_EU
#define NAME_Y_OFFSET 16
#else
#define NAME_Y_OFFSET 0
#endif


int get_front_ot(void);
void menu_font_draw_text(int, int, int, char *);
struct PulseState;
int darken_box(int, int, int);
void pulse_box(int, int, struct PulseState *);
void car_spec_draw_fitted_parts(unsigned short *);
void car_spec_draw_specs(unsigned short *, struct CarDbEntry *);

void car_spec_draw(void)
{
    int ot;
    unsigned short *car;
    struct CarDb *db;
    struct CarDbEntry *entry;
    char name[256];
    CarNameRect rect;

    ot = get_front_ot();
    car = (unsigned short *)car_spec_car;
    db = car_db_get_table(13);
    entry = db->entries;
    entry = &entry[(*car & 0xfff) - 1];
    crt_strcpy(name, car_name_string(db, entry->model_name));
    crt_strcat(name, " ");
    crt_strcat(name, car_name_string(db, entry->suffix_name));
    menu_font_draw_text(ot, 32, 32 + NAME_Y_OFFSET, name);

    {
        CarNameRect bounds;
        bounds.x0 = 546;
        bounds.y0 = 58 + NAME_Y_OFFSET;
        bounds.x1 = 615;
        bounds.y1 = 93 + NAME_Y_OFFSET;
        rect = bounds;
    }
    if (car_spec_mode == 2) {
        pulse_box(ot, (int)&rect, 0);
    } else {
        darken_box(ot, (int)&rect, 255);
    }
    if (car_spec_page == 0) {
        car_spec_draw_specs(car, entry);
    } else if (car_spec_page == 1) {
        car_spec_draw_fitted_parts(car);
    }
}

/* Car-spec page: its state, the rotary car table and the page's link commands. */

extern const char g_f67c_car_0[];
extern const char g_f67c_car_1[];
extern const char g_f67c_car_2[];
extern const char g_f67c_car_3[];
extern const char g_f67c_car_4[];
extern const char g_f67c_car_5[];
extern const char g_f67c_car_6[];
extern const char g_f67c_car_7[];
extern const char g_f67c_car_8[];
extern const char g_f67c_car_9[];
extern const char g_f67c_car_10[];

short car_spec_return_page = 0;
char car_spec_mode = 0;
char car_spec_page = 0;
int car_spec_car = 0;
int g_gtmenu_car_spec_record = 0;
int car_spec_power = 0;

RotaryCar g_gtmenu_rotary_car_table[12] = {
    { (char *)g_f67c_car_0, 2 },
    { (char *)g_f67c_car_1, 3 },
    { (char *)g_f67c_car_2, 2 },
    { (char *)g_f67c_car_3, 2 },
    { (char *)g_f67c_car_4, 2 },
    { (char *)g_f67c_car_5, 2 },
    { (char *)g_f67c_car_6, 2 },
    { (char *)g_f67c_car_7, 2 },
    { (char *)g_f67c_car_8, 2 },
    { (char *)g_f67c_car_9, 4 },
    { (char *)g_f67c_car_10, 2 },
    { 0, 0 },
};


void menu_play_sfx_gtmenu(int);
void load_menu_page(const char *);
void car_spec_close(void);
void car_spec_restore_default_event(void);
int dispatch_menu_command(void);

static const char g_carspec_1[] = "CARSPEC_1";
const char g_car_spec_htm[] = "CAR-SPEC.HTM";

int car_spec_command(void)
{
    int mode = car_spec_mode;
    int handled = 0;
    const char *command = g_gtmenu_hovered_link_cmd;

    if (mode == 2) {
        if (strcmp(command, g_carspec_1) == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page(g_car_spec_htm);
            car_spec_page = 0;
        } else if (strcmp(command, "CARSPEC_2") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page("CAR-SPEC2.HTM");
            car_spec_page = 1;
        }
    }
    if (!handled) {
        if (strcmp(command, "CARSPEC_BACK") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            car_spec_close();
        } else if (dispatch_menu_command() != 0) {
            handled = 1;
            car_spec_restore_default_event();
        } else {
            menu_play_sfx_gtmenu(6);
        }
    }
    return handled;
}
