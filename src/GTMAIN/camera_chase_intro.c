#include "race_camera.h"
#include "vector_math.h"
#include "gtmain_internal.h"
/* The race camera beside the followed car: the start countdown's fly-in through keyframed
 * offsets and angles, and the chase views behind the car. */

#if defined(VERSION_US) || defined(VERSION_EU)
Vec3i g_gtmain_chase_view_offsets[3] = {
    { 0, 0xcccc, 0 },
    { 0, 0x19999, -0x4cccc },
    { 0, 0x1cccc, -0x6cccc },
};
unsigned short g_gtmain_chase_view_pitches[4] = { 0, 0, 0, 0 };
#endif
static Vec3i g_gtmain_intro_cam_offsets_a[3] = {
    { 0, 65536, -89128 },
    { 0, 117964, -445644 },
    { 0, 170393, -1310720 },
};
#if defined(VERSION_US) || defined(VERSION_EU)
Vec3i g_gtmain_intro_cam_offsets_b[3] = {
    { 0, 104857, -314572 },
    { 0, 117964, -445644 },
    { 0, 170393, -1310720 },
};
#endif
static SVECTOR g_gtmain_intro_cam_angles_a[3] = {
    { -128, 0, 0, 0 },
    { -128, 0, 0, 0 },
    { 0, 2048, 0, 0 },
};
static SVECTOR g_gtmain_intro_cam_angles_b[3] = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 2048, 0, 0 },
};
#ifdef VERSION_US
int g_gtmain_intro_cam_segment_frames_a[2] = { 108, 336 };
int g_gtmain_intro_cam_segment_frames_b[2] = { -1, 443 };
#elif defined(VERSION_EU)
int g_gtmain_intro_cam_segment_frames_a[2] = { 90, 280 };
int g_gtmain_intro_cam_segment_frames_b[2] = { -1, 370 };
#else
int g_gtmain_intro_cam_segment_frames_a[2] = { 78, 288 };
int g_gtmain_intro_cam_segment_frames_b[2] = { -1, 366 };
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_west_camera_preset;
#else
extern int g_gtmain_default_camera_preset;
#endif
int vec3_lerp_q12(int *dst, int *a, int *b, int t);

#ifdef VERSION_EU
#define START_CAM_DELAY 100
#else
#define START_CAM_DELAY 120
#endif

void camera_update_start_intro(RaceCamera *cam)
{
    CarSlot *car;
    int *pos;
    int frame;
    int i;
    int dur;
    int t;
    unsigned short track_pos;
    int fps_mode;
#if defined(VERSION_US) || defined(VERSION_EU)
    Vec3i *ofs_tab;
#endif
    SVECTOR *rot_tab;
    int *dur_tab;
    Vec3i ofs;
    SVECTOR rot;
    SVECTOR rot0;
    SVECTOR rot1;
    short *mat;

    car = cam->car;
    pos = &cam->pos.x;
    camera_set_projection(cam, cam->proj_dist);

    frame = start_countdown_frames;
    track_pos = car->track_pos;
    fps_mode = frame_rate_mode;
    cam->track_pos = track_pos;
    if (fps_mode != 1) {
        frame <<= 1;
    }
    frame -= START_CAM_DELAY;
    if (frame < 0) {
        frame = 0;
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    switch (g_gtmain_west_camera_preset) {
    default:
        ofs_tab = g_gtmain_intro_cam_offsets_a;
        rot_tab = g_gtmain_intro_cam_angles_a;
        dur_tab = g_gtmain_intro_cam_segment_frames_a;
        break;
    case 1:
        ofs_tab = g_gtmain_intro_cam_offsets_b;
        rot_tab = g_gtmain_intro_cam_angles_b;
        dur_tab = g_gtmain_intro_cam_segment_frames_a;
        break;
    case 2:
        ofs_tab = g_gtmain_intro_cam_offsets_a;
        rot_tab = g_gtmain_intro_cam_angles_b;
        dur_tab = g_gtmain_intro_cam_segment_frames_b;
        break;
    }
#else
    rot_tab = g_gtmain_intro_cam_angles_a;
    dur_tab = g_gtmain_intro_cam_segment_frames_a;
    if (*(unsigned char *)&g_gtmain_default_camera_preset != 0) {
        rot_tab = g_gtmain_intro_cam_angles_b;
        dur_tab = g_gtmain_intro_cam_segment_frames_b;
    }
#endif

    for (i = 0; i < 3; i++) {
        dur = dur_tab[i];
        if (frame < dur) {
            break;
        }
        frame -= dur;
    }

    t = (frame << 12) / dur;
    rot0.vy = car->world_rot[1] + rot_tab[i].vy;
    rot0.vx = rot_tab[i].vx;
    rot0.vz = rot_tab[i].vz;
    rot1.vy = car->world_rot[1] + rot_tab[i + 1].vy;
    rot1.vx = rot_tab[i + 1].vx;
    rot1.vz = rot_tab[i + 1].vz;
    angles_lerp(&rot, &rot0, &rot1, t);

    mat = (short *)(pos + 5);
    rotation_from_yxz(mat, rot.vy, rot.vx, rot.vz);
#if defined(VERSION_US) || defined(VERSION_EU)
    vec3_lerp_q12(&ofs, &ofs_tab[i], &ofs_tab[i + 1], t);
#else
    vec3_lerp_q12(&ofs, &g_gtmain_intro_cam_offsets_a[i], &g_gtmain_intro_cam_offsets_a[i + 1], t);
#endif
    rotate_vector_long(&ofs.x, mat, &ofs.x);

    pos[0] = car->world_pos[0] + ofs.x;
    pos[1] = car->world_pos[1] + ofs.y;
    pos[2] = car->world_pos[2] + ofs.z;
}

extern Vec3i g_gtmain_chase_view_offsets[];
extern unsigned short g_gtmain_chase_view_pitches[];

#if defined(VERSION_US) || defined(VERSION_EU)
#define LAST_CHASE_VIEW 2
#else
#define LAST_CHASE_VIEW 1
#endif

static inline int lerp_angle_delta(int a, int b, int frac)
{
    return ((((short)b - (short)a) << 20) >> 20) * frac >> 12;
}

static inline int lerp_angle(int a, int b, int frac)
{
    return lerp_angle_delta(a, b, frac) + a;
}

void camera_update_chase(RaceCamera *cam)
{
    Vec3i ofs;
    short ofs_mat[12];
    CarSlot *car;
    int *pos;
    int t;
    int view;
    int next;
    int frac;
    int yaw_add;
    int p0, r0, y0;
    int p1, r1, y1;
#if defined(VERSION_US) || defined(VERSION_EU)
    int ofs_pitch, ofs_roll;
#endif
    short pitch, roll, yaw;
    int fwd_yaw;

    car = cam->car;
    pos = &cam->pos.x;
    camera_set_projection(cam, cam->proj_dist);

    /* explicit zero-init preserves o1_sched register allocation */
    t = 0;
    view = cam->chase_view_cur;
    cam->track_pos = car->track_pos;
    next = view + 1;
    if (view == LAST_CHASE_VIEW) {
        next = LAST_CHASE_VIEW;
    }

    yaw_add = (unsigned short)car->phys.f28;
    frac = t << 12;
    if (view == 0) {
        p0 = car->world_rot[0];
        r0 = car->world_rot[2];
        y0 = 0;
        if (cam->look_back != 0) {
            p0 = -p0;
            r0 = -r0;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        ofs_pitch = p0;
        ofs_roll = r0;
#endif
    } else {
        y0 = yaw_add;
        p0 = g_gtmain_chase_view_pitches[view];
        r0 = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
        ofs_pitch = 0;
        ofs_roll = 0;
#endif
    }

    y1 = 0;
    p1 = g_gtmain_chase_view_pitches[next];
    r1 = 0;
    if (next != 0) {
        y1 = yaw_add;
    } else {
        /* explicit else zero-assignment preserves branch and register layout */
        r1 = 0;
    }

    pitch = p0 + lerp_angle_delta(p0, p1, frac);
    roll = r0 + lerp_angle_delta(r0, r1, frac);
    fwd_yaw = lerp_angle(y0, y1, frac) + car->world_rot[1];
    yaw = fwd_yaw;
    if (cam->look_back != 0) {
        yaw = fwd_yaw + 0x800;
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    rotation_from_yxz(ofs_mat, yaw, (short)ofs_pitch, (short)ofs_roll);
#else
    rotation_from_yxz(ofs_mat, yaw, 0, 0);
#endif
    rotation_from_yxz((short *)(pos + 5), yaw, pitch, roll);
    vec3_lerp_q12(&ofs, &g_gtmain_chase_view_offsets[view], &g_gtmain_chase_view_offsets[next], frac);
    rotate_vector_long(&ofs.x, ofs_mat, &ofs.x);

    pos[0] = car->world_pos[0] + ofs.x;
    pos[1] = car->world_pos[1] + ofs.y;
    pos[2] = car->world_pos[2] + ofs.z;
}

/* Race camera placed at one of six fixed angles around the followed car; angle 0 is the
 * chase camera. */

/* An angle's turn from the car's heading, 4096 to a turn, and its offset in the car's frame. */
typedef struct {
    unsigned short yaw;
    unsigned short pitch;
    Vec3i ofs;
} CamPreset;

enum {
    CAM_PRESET_CHASE = 0,
    CAM_PRESET_FRONT_HOOD = 1,
    CAM_PRESET_REAR_LEFT = 2,
    CAM_PRESET_REAR_RIGHT = 3,
    CAM_PRESET_LEFT_SIDE = 4,
    CAM_PRESET_RIGHT_SIDE = 5
};

extern CamPreset k_gtmain_replay_cam_presets[];

void camera_place_car_angle(RaceCamera *cam, int angle, int fov)
{
    short mat[12];
    Vec3i ofs;
    CarSlot *car;
    int *pos;
    int pitch, roll, car_yaw, yaw, yaw_add, preset_dyaw, preset_dpitch, preset_droll;
    int view_yaw, view_pitch, view_roll;

    car = cam->car;
    camera_set_projection(cam, fov);
    pos = &cam->pos.x;
    cam->track_pos = car->track_pos;
    pitch = car->world_rot[0];
    roll = car->world_rot[2];
    yaw_add = (unsigned short)car->phys.f28;
    preset_dyaw = k_gtmain_replay_cam_presets[angle].yaw;
    preset_dpitch = k_gtmain_replay_cam_presets[angle].pitch;
    car_yaw = car->world_rot[1];
    preset_droll = 0; /* presets have no roll offset */
    switch (angle) {
    case CAM_PRESET_CHASE:
        /* kept: preserves GCC 2.7.2 register priority so fov stays in $s1 ahead of car_yaw */
        do {
            cam->chase_view_cur = 0;
            cam->in_car = 1;
            cam->proj_dist = fov;
            camera_update_chase(cam);
        } while (0);
        return;
    case CAM_PRESET_FRONT_HOOD:
    case CAM_PRESET_REAR_LEFT:
    case CAM_PRESET_REAR_RIGHT:
        roll = 0;
        pitch = 0;
        break;
    case CAM_PRESET_LEFT_SIDE:
    case CAM_PRESET_RIGHT_SIDE:
        yaw_add = 0;
        break;
    }
    /* kept: prevents CSE from folding preset_droll = 0 out of view_roll = roll + preset_droll */
    do {
        yaw = car_yaw + yaw_add;
        view_yaw = yaw + preset_dyaw;
        view_pitch = pitch + preset_dpitch;
        view_roll = roll + preset_droll;
        rotation_from_yxz(mat, (short)yaw, (short)pitch, (short)roll);
        rotation_from_yxz((short *)(pos + 5), (short)view_yaw, (short)view_pitch, (short)view_roll);
        rotate_vector_long(&ofs.x, mat, &k_gtmain_replay_cam_presets[angle].ofs.x);
    } while (0);
    pos[0] = car->world_pos[0] + ofs.x;
    pos[1] = car->world_pos[1] + ofs.y;
    pos[2] = car->world_pos[2] + ofs.z;
}

static CamPreset k_gtmain_replay_cam_presets[6] = {
    { 0, 0, { 0, 0, 0 } },
    { 2048, 0xff1d, { 0, 0x20000, 0x50000 } },
    { 125, 0, { -0x20000, 0x10000, -0x50000 } },
    { 0xff83, 0, { 0x20000, 0x10000, -0x50000 } },
    { 0, 0, { -0x18000, 0x8000, 0 } },
    { 0, 0, { 0x18000, 0x8000, 0 } },
};


void camera_update_replay_angle(char *cam)
{
    camera_place_car_angle(cam, cam[0x100], 164);
}

/* Race camera behind the driven car: one control looks back while held, another steps the
 * chase view, which the shown view follows; view 0 is from the car. */

#if defined(VERSION_US)
extern short g_gtmain_us_session_options_block;
#define UPDATE_SETTING g_gtmain_us_session_options_block
#elif defined(VERSION_EU)
extern short g_gtmain_eu_session_camera_setting;
#define UPDATE_SETTING g_gtmain_eu_session_camera_setting
#else
extern int g_gtmain_session_camera_setting;
#define UPDATE_SETTING (*(short *)&g_gtmain_session_camera_setting)
#endif

void camera_cycle_car(RaceCamera *cam, int buttons);

void camera_update_driver(RaceCamera *cam)
{
    PlayerPad *pad;
    int replay;
    unsigned short trig;
    unsigned short buttons;
    unsigned short pressed;
    int view;
#if defined(VERSION_US) || defined(VERSION_EU)
    int result;
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
    int view_cur;
#endif
    int mode;

    pad = cam->pad;
    trig = pad->raw.trig;
    replay = replay_mode;
    buttons = pad->buttons;
    pressed = pad->pressed;
    mode = (unsigned char)(buttons & 0x100);
    if (replay == 1) {
        camera_cycle_car(cam, trig);
    }
    if (!mode) {
        if ((buttons & 0x100) != 0) {
            cam->look_back = 1;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        view = cam->chase_view;
        if ((pressed & 0x200) != 0) {
            if (view >= 2) {
                view = 0;
            } else {
                ++view;
            }
        }
        result = view;
        if (view) {
            view = result;
        }
        cam->chase_view = result;
        cam->chase_view_cur = result;
        if (result <= 0)
#else
        view = cam->chase_view;
        view_cur = cam->chase_view_cur;
        if ((pressed & 0x200) != 0) {
            if (view > 0) {
                view = 0;
            } else {
                ++view;
            }
        }
        {
            int increasing = view_cur < view;
            int target = view;
            if (increasing) {
                ++view_cur;
            } else if (target < view_cur) {
                --view_cur;
                if (view_cur < 0) {
                    view_cur = 0;
                }
            }
        }
        cam->chase_view = view;
        cam->chase_view_cur = view_cur;
        if (view_cur <= 0)
#endif
        {
            cam->in_car = 1;
        }
        cam->proj_dist = UPDATE_SETTING;
        camera_update_chase(cam);
    } else {
        camera_update_replay_angle((char *)cam);
    }
}
