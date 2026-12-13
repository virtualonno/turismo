#include <sys/types.h>
#include <libgte.h>
#include "car_physics.h"
#include "car_pose.h"
#include "ctrl_stream.h"
#include "gt_render.h"
#include "input_stream.h"
#include "vector_math.h"
#include "gtmain_internal.h"

/* Passes a player car's vibration to its pad, stilled once the race finishes;
   off in replays or when vibration is switched off. */

extern int g_gtmain_vibration_disable_flag;
void pad_set_actuator(int port, int small_motor, int large_motor);

enum {
    VIB_DRIVER_P1 = 1,
    VIB_DRIVER_P2 = 2
};

void update_car_vibration(CarSlot *car)
{
    int driver;
    int port;
    int level;
    int finish;
    int on;

    if (replay_mode != 1 && *(unsigned char *)&g_gtmain_vibration_disable_flag == 0) {
        driver = car->driver;
        switch (driver) {
        case VIB_DRIVER_P1:
            port = 0;
            break;
        case VIB_DRIVER_P2:
            port = 4;
            break;
        default:
            return;
        }
        level = car->phys.vibration_level;
        finish = g_gtmain_finish_phase;
        on = car->phys.vibration_on;
        if (finish != 0) {
            level = 0;
            on = 0;
        }
        pad_set_actuator(port, on, level);
    }
}

static short k_gtmain_replay_throttle_lut[16] = {
    0x0000, 0x0111, 0x0222, 0x0333, 0x0444, 0x0555, 0x0666, 0x0777,
    0x0889, 0x099a, 0x0aab, 0x0bbb, 0x0ccd, 0x0dde, 0x0eef, 0x1000,
};

typedef struct DecodedCarControls {
    short flags;
    short steer;
    short brake;
    short throttle;
    signed char f8;
    signed char f9;
    signed char fA;
} DecodedCarControls;

/* Analog channel bits in PlayerPad.analog (distinct from raw pad masks). */
#define PAD_ANALOG_STEER    1
#define PAD_ANALOG_THROTTLE 2
#define PAD_ANALOG_BRAKE    4

/* Mapped driving control bits in PlayerPad.buttons (not raw PS1 button masks). */
#define MAPPED_DRIVE_STEER_POS    1
#define MAPPED_DRIVE_STEER_NEG    2
#define MAPPED_DRIVE_THROTTLE_BIT 2
#define MAPPED_DRIVE_BRAKE_BIT    3
#define MAPPED_DRIVE_REVERSE_BIT  4
#define MAPPED_DRIVE_SHIFT_UP_BIT 5
#define MAPPED_DRIVE_SHIFT_DN_BIT 6
#define MAPPED_DRIVE_HANDBRAKE_BIT 7

void decode_car_controls(DecodedCarControls *dst, PlayerPad *pad, int mode, struct InputStream *input)
{
    unsigned short buttons;
    int flags;
    int steer;
    int pedal_val;

    if (g_gtmain_prestart_gear_select != 0) {
        pad->steer = 0;
        pad->throttle = 0;
        pad->brake = 0;
        pad->buttons &= 0xff00;
    }
    switch (mode) {
    case CTRL_STREAM_RECORD_A:
    case CTRL_STREAM_RECORD_B:
        input_stream_record(input, pad);
        break;
    case CTRL_STREAM_PLAY:
        input_stream_play(input, pad);
        break;
    }
    buttons = pad->buttons;
    flags = pad->analog;
    dst->f9 = (buttons >> MAPPED_DRIVE_REVERSE_BIT) & 1;
    dst->fA = (buttons >> MAPPED_DRIVE_HANDBRAKE_BIT) & 1;
    dst->f8 = ((buttons >> MAPPED_DRIVE_SHIFT_UP_BIT) & 1) - ((buttons >> MAPPED_DRIVE_SHIFT_DN_BIT) & 1);
    dst->flags = flags;
    if ((flags & PAD_ANALOG_STEER) == 0) {
        steer = 0;
        if (buttons & MAPPED_DRIVE_STEER_POS) {
            steer += 2;
        }
        if (buttons & MAPPED_DRIVE_STEER_NEG) {
            steer -= 2;
        }
    } else {
        steer = pad->steer;
        steer <<= 6;
        steer = -steer;
    }
    dst->steer = steer;
    if ((flags & PAD_ANALOG_THROTTLE) == 0) {
        pedal_val = (buttons >> MAPPED_DRIVE_THROTTLE_BIT) & 1;
    } else {
        pedal_val = k_gtmain_replay_throttle_lut[pad->throttle & 0xf];
    }
    dst->throttle = pedal_val;
#if defined(VERSION_US) || defined(VERSION_EU)
    if ((flags & PAD_ANALOG_BRAKE) == 0)
#else
    /* JP checks the throttle-analog bit (mask 2) for brake as well. */
    if ((flags & PAD_ANALOG_THROTTLE) == 0)
#endif
    {
        pedal_val = (buttons >> MAPPED_DRIVE_BRAKE_BIT) & 1;
    } else {
        pedal_val = k_gtmain_replay_throttle_lut[pad->brake & 0xf];
    }
    dst->brake = pedal_val;
}
#undef PAD_ANALOG_STEER
#undef PAD_ANALOG_THROTTLE
#undef PAD_ANALOG_BRAKE
#undef MAPPED_DRIVE_STEER_POS
#undef MAPPED_DRIVE_STEER_NEG
#undef MAPPED_DRIVE_THROTTLE_BIT
#undef MAPPED_DRIVE_BRAKE_BIT
#undef MAPPED_DRIVE_REVERSE_BIT
#undef MAPPED_DRIVE_SHIFT_UP_BIT
#undef MAPPED_DRIVE_SHIFT_DN_BIT
#undef MAPPED_DRIVE_HANDBRAKE_BIT

/* Converts a physics pose to the renderer's coordinates and rotation matrix. */

void physics_to_render_pose(RenderPose *pose, PhysicsPose *phys)
{
    int a, b, c;

    a = phys->pos.x;
    b = phys->pos.z;
    c = phys->pos.y;
    pose->pos.x = a << 4;
    pose->pos.y = b << 4;
    pose->pos.z = c << 4;
    a = phys->v[1].vx;
    b = phys->v[1].vz;
    c = phys->v[1].vy;
    pose->m[0][0] = a;
    pose->m[1][0] = b;
    pose->m[2][0] = c;
    a = phys->v[2].vx;
    b = phys->v[2].vz;
    c = phys->v[2].vy;
    pose->m[0][1] = a;
    pose->m[1][1] = b;
    pose->m[2][1] = c;
    a = phys->v[0].vx;
    b = phys->v[0].vz;
    c = phys->v[0].vy;
    pose->m[0][2] = a;
    pose->m[1][2] = b;
    pose->m[2][2] = c;
}

/* Per-frame render pose of a car: both physics poses converted, then shifted by the rotated
 * body offset, and the wheel positions placed from their suspension offsets. */

void matrix_to_rot(SVECTOR *rot, MATRIX *mat);

void update_car_render_pose(CarSlot *car)
{
    CarPhys *phys;
    int dx, dy, dz;
    int px, py, pz;
    int qx, qy, qz;
    int z_off;
    int m0, m1;
    WheelPhys *wp;
    WheelPlacement *wl;
    int i;

    car->track_pos = car->phys.course_sector;
    car->old_pos = car->pose[0].pos;
    physics_to_render_pose(&car->pose[0], (PhysicsPose *)&car->phys.pos);
    physics_to_render_pose(&car->pose[1], (PhysicsPose *)&car->phys.body_pos);
    matrix_to_rot(&car->pose[0].rot, (MATRIX *)car->pose[0].m);

    phys = &car->phys;
    {
        const int *m = (const int *)car->pose[0].m;
        int raw_z = car->phys.cfg.c418;
        int m_init = m[0];
        z_off = -raw_z;
        /* kept: block sched2 from hoisting m[1] ahead of -c418 across the 3-cycle load-use delay */
        __asm__ volatile ("" : "=r"(z_off) : "0"(z_off));
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m_init));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile ("ctc2 %0, $4" : : "r"(m0));
    }
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(0), "r"(z_off));
    GTE_RTV0_SF0();

    px = car->pose[0].pos.x;
    py = car->pose[0].pos.y;
    pz = car->pose[0].pos.z;
    GTE_MFC2(25, dx);
    GTE_MFC2(26, dy);
    GTE_MFC2(27, dz);
    dx >>= 8;
    dy >>= 8;
    dz >>= 8;
    wp = car->phys.w;
    wl = car->wheel_place;
    qx = car->pose[1].pos.x;
    qy = car->pose[1].pos.y;
    qz = car->pose[1].pos.z;
    px += dx;
    py += dy;
    pz += dz;
    qx += dx;
    qy += dy;
    qz += dz;
    car->pose[0].pos.x = px;
    car->pose[0].pos.y = py;
    car->pose[0].pos.z = pz;
    car->pose[1].pos.x = qx;
    car->pose[1].pos.y = qy;
    car->pose[1].pos.z = qz;

    for (i = 0; i < 4; i++) {
        struct OffsetWords { int xy, z; };
        int comp, w0e;

        comp = wp->comp;
        w0e = wp->w0e;
        wl->offset.vy = w0e - comp;
        __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                          : : "m"(((struct OffsetWords *)&wl->offset)->xy), "m"(((struct OffsetWords *)&wl->offset)->z));
        GTE_RTV0_SF0();
        GTE_MFC2(25, dx);
        GTE_MFC2(26, dy);
        GTE_MFC2(27, dz);
        dx = px + (dx >> 8);
        dy = py + (dy >> 8);
        dz = pz + (dz >> 8);
        wp++;
        wl->pos.x = dx;
        wl->pos.y = dy;
        wl->pos.z = dz;
        wl++;
    }

    vector_subtract(&car->delta.x, &car->pose[0].pos.x, &car->old_pos.x);
    car->skid_volume_sum = (phys->w[0].skid_volume + phys->w[1].skid_volume +
                            phys->w[2].skid_volume + phys->w[3].skid_volume) * 32;
}

/* Steps every car once per frame: physics, standings, vibration, wheel smoke and the license test result. */

extern signed char g_gtmain_pit_menu_stage_flag;
extern unsigned char g_gtmain_session_exit_code;
extern short g_gtmain_finish_phase;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
void sort_race_standings(void);
void evaluate_license_test_result(void);
char *alloc_smoke_particle(void);
struct SmokeParticleInitState;
void init_smoke_particle(struct SmokeParticleInitState *particle);
void step_race_physics(void);

/* A smoke particle; update_smoke_particles raises y and counts life down. */
typedef struct {
    char lead_padding[12];
    Vec3i pos;
    char before_life_padding[6];
    short life;
} SmokeParticle;

void update_race_cars(void)
{
    CarSlot *car;
    int i, j;
    int smoke;
    SmokeParticle *particle;

    step_race_physics();
    if (g_gtmain_finish_phase) {
        sort_race_standings();
    }
    car = (CarSlot *)g_gtmain_car_slots;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        update_car_vibration(car);
        for (j = 0; j < 4; j++) {
            smoke = car->phys.w[j].smoke;
            if (smoke >= 0x80) {
                particle = (SmokeParticle *)alloc_smoke_particle();
                if (particle) {
                    init_smoke_particle(particle);
                    particle->pos = car->wheel_place[j].pos;
                    particle->life = smoke * 16;
                }
            }
        }
    }
    evaluate_license_test_result();
    if (((CarSlot *)g_gtmain_car_slots)->phys.timer_0c && g_gtmain_pit_menu_stage_flag) {
        g_gtmain_session_exit_code = 5;
    }
}

struct CourseSurfaceQuery {
    int f0;
    unsigned short f4;
    short pad;
    int x;
    int z;
    int y;
    int out;
};

int probe_course_surface(int x, int z, int y, unsigned int *sector)
{
    struct CourseSurfaceQuery st;
    int v;
    st.f4 = *(unsigned short *)sector;
    st.x = x << 4;
    st.z = y << 4;
    st.y = z << 4;
    query_course_surface(&st);
    *sector = st.f4;
    v = st.out;
    if (v != 0x7fffffff) {
        v >>= 4;
    }
    return v;
}

/* Race standings: links the cars in finishing order and gives each its place. */

extern int g_gtmain_race_order_list_head;
extern int replay_mode;
extern unsigned char g_gtmain_grid_order_map[];
extern short g_gtmain_total_entrant_slots;

void sort_race_standings(void)
{
    CarSlot *car;
    CarSlot *p;
    CarSlot *prev;
    unsigned int finish_time;
    int rank;
    int i;

    g_gtmain_race_order_list_head = 0;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        finish_time = car->finish_time;
        rank = car->phys.rank;
        prev = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            if (finish_time < p->finish_time) {
                break;
            }
            if (finish_time == p->finish_time && finish_time == -1 && rank < p->phys.rank) {
                break;
            }
            prev = p;
        }
        car->race_next = p;
        if (prev == 0) {
            g_gtmain_race_order_list_head = (int)car;
        } else {
            prev->race_next = car;
        }
    }
    if (replay_mode == 0) {
        i = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            g_gtmain_grid_order_map[p->entry] = i;
            p->race_place = i;
            i++;
        }
    }
}

extern signed char g_gtmain_player_car_slot_meta[];

enum {
    STANDINGS_CAR_P1 = 1,
    STANDINGS_CAR_P2 = 2
};

void record_player_positions(void)
{
    CarSlot *car;
    int i;

    i = 0;
    for (car = (CarSlot *)g_gtmain_race_order_list_head; car != 0; car = car->race_next) {
        switch (car->driver) {
        case STANDINGS_CAR_P1:
            g_gtmain_player_car_slot_meta[1] = i;
            break;
        case STANDINGS_CAR_P2:
            g_gtmain_player_car_slot_meta[4] = i;
            break;
        }
        i++;
    }
}

void commit_player_positions(void)
{
    if (replay_mode == 0) {
        g_gtmain_player_car_slot_meta[2] = g_gtmain_player_car_slot_meta[1];
        g_gtmain_player_car_slot_meta[5] = g_gtmain_player_car_slot_meta[4];
    }
}

extern int g_gtmain_champ_standings_head;

void snapshot_race_standings(void)
{
    int i;
    CarSlot *car;

    g_gtmain_champ_standings_head = g_gtmain_race_order_list_head;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        car->next = car->race_next;
    }
}

extern signed char g_gtmain_champ_place_points[20];
extern int g_gtmain_champ_overall_place;

void sort_championship_standings(void)
{
    int i;
    CarSlot *entry;
    CarSlot *prev;
    CarSlot *curr;
    unsigned short key;

    g_gtmain_champ_standings_head = 0;
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        entry = &((CarSlot *)g_gtmain_car_slots)[i];
        prev = 0;
        curr = (CarSlot *)g_gtmain_champ_standings_head;
        key = (entry->champ_points += g_gtmain_champ_place_points[entry->race_place]);
        while (curr != 0 && key < curr->champ_points) {
            prev = curr;
            curr = curr->next;
        }
        entry->next = curr;
        if (prev == 0)
            g_gtmain_champ_standings_head = (int)entry;
        else
            prev->next = entry;
    }
    entry = (CarSlot *)g_gtmain_car_slots;
    curr = (CarSlot *)g_gtmain_champ_standings_head;
    for (i = 0; curr != entry; i++)
        curr = curr->next;
    *(unsigned char *)&g_gtmain_champ_overall_place = i;
}
