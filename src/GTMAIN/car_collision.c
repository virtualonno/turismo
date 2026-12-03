#include "car_physics.h"
#include "car_pose.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"

/* Per-step car readouts: speed in the car's own axes, the speedometer and
 * rpm, wheel spin angles, and the pad's vibration, skid volume and smoke. */

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern int frame_rate;

void car_update_local_velocities(CarSlot *cars, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        PhysicsPose *pose = (PhysicsPose *)&car->pos;
        int spin;
        int w;

        car->fwd_speed =
            FMUL((long long)car->vel[0], (long long)pose->v[0].vx) +
            FMUL((long long)car->vel[1], (long long)pose->v[0].vy) +
            FMUL((long long)car->vel[2], (long long)pose->v[0].vz);
        car->side_speed = dot_long_short(car->vel, &pose->v[1].vx);

        if (car->axle_flags[0] == 0) {
            car->axle_fwd_speed[0] = car->fwd_speed;
        }
        if (car->axle_flags[1] == 0) {
            car->axle_fwd_speed[1] = car->fwd_speed;
        }

#if defined(VERSION_US)
        {
            int speed;
            if (car->fwd_speed >= 0) {
                speed = car->fwd_speed;
            } else {
                speed = -car->fwd_speed;
            }
            car->speedometer = FMUL(speed, 9164) >> 12;
        }
#elif defined(VERSION_EU)
        {
            int speed;
            if (car->fwd_speed >= 0) {
                speed = car->fwd_speed;
            } else {
                speed = -car->fwd_speed;
            }
            car->speedometer = FMUL(speed, 14745) >> 12;
        }
#else
        if (car->fwd_speed >= 0) {
            car->speedometer = FMUL(14745, car->fwd_speed) >> 12;
        } else {
            car->speedometer = FMUL(-car->fwd_speed, 14745) >> 12;
        }
#endif

        car->rpm = (car->engine_speed * 60) / 4096;
        if (car->rpm < cfg->idle_rpm) {
            car->rpm = cfg->idle_rpm - 1;
        }

        spin = FMUL_16(PHYS_SCRATCH->step_time, car->axle_fwd_speed[0]);
        spin = FMUL((long long)spin, (long long)cfg->inv_tire_radius[0]);
        spin = FMUL(spin, 652);
        car->w[0].spin_angle += spin;
        car->w[1].spin_angle += spin;

        spin = FMUL_16(PHYS_SCRATCH->step_time, car->axle_fwd_speed[1]);
        spin = FMUL((long long)spin, (long long)cfg->inv_tire_radius[1]);
        spin = FMUL(spin, 652);
        car->w[2].spin_angle += spin;
        car->w[3].spin_angle += spin;

        for (w = 0; w < 4; w++) {
            WheelPhys *wheel = &car->w[w];
            while (wheel->spin_angle >= 4096) {
                wheel->spin_angle -= 4096;
            }
            while (wheel->spin_angle < 0) {
                wheel->spin_angle += 4096;
            }
        }
    }
}

void car_update_feedback(CarPhys *car)
{
    int slow;
    int dust_sum;
    int damper_vib;
    int surface_vib;
    int hit_vib;
    int drive_vib;
    int resist_vib;
    int base_vib;
    int side_speed[4];
    int i;
    int *step_time;
    int vib;
    int speed;

    slow = (car->fwd_speed >= -2275 && car->fwd_speed <= 2275 &&
            car->side_speed >= -2275 && car->side_speed <= 2275);

    dust_sum = 0;
    damper_vib = 0;
    surface_vib = 0;
    hit_vib = 0;

    drive_vib = car->w[0].slip;
    drive_vib = FMUL((drive_vib = FMUL(drive_vib, drive_vib) + 409), car->front_drive_force);
    if (drive_vib < 0) drive_vib = -drive_vib;
    drive_vib = (drive_vib * 2) / 3;
    if (drive_vib > 1365) drive_vib = 1365;

    resist_vib = car->front_resist_force;
    resist_vib /= 12;
    resist_vib = FMUL(resist_vib, resist_vib);
    if (resist_vib > 1365) resist_vib = 1365;
    if (slow != 0) resist_vib = 0;

    base_vib = drive_vib + resist_vib;

    if (car->timer_22 == frame_rate || car->impact_peak < car->impact) {
        car->impact_peak = car->impact;
    } else if (car->timer_22 < (frame_rate * 3) / 5) {
        car->impact_peak = 0;
    }

    if (car->impact_peak != 0) {
        int v = car->impact_peak << 3;
        hit_vib = v + 1024;
    }

    {
        int front = FMUL(gt_cos_tbl[car->steer_angle & 0xfff], car->axle_side_speed[0])
                  + FMUL(gt_sin_tbl[car->steer_angle & 0xfff], car->fwd_speed);
        side_speed[0] = side_speed[1] = front;
        side_speed[2] = side_speed[3] = car->axle_side_speed[1];
    }

    for (i = 0, step_time = &SCRATCH_STEP_TIME; i < 4; i++) {
        WheelPhys *w = &car->w[i];

        if (car->flag_698 == 0) {
            if (w->damper_f > 0) {
                int v = w->damper_f / 12;
                if (v > 4096) v = 4096;
                damper_vib += v;
            }
            if (i < 2 && w->surface == 1) {
                int v = FMUL(w->force_total / 8, car->fwd_speed / 64);
#if defined(VERSION_US) || defined(VERSION_EU)
                if (v < 0) v = -v;
#endif
                if (v > 1024) v = 1024;
                surface_vib += v;
            }
        }

        if (w->grounded == 0) {
            w->skid_volume = 0;
            w->long_slip = 0;
            w->smoke = 0;
        } else {
            int s = (side_speed[i] * 80) / 4096;
            int sq = s * s;
            int lvl;
            s = sq / 4096;
            if (s > 128) s = 128;

            if (w->long_slip == 127) {
                lvl = (slow == 0) ? 192 : 0;
            } else if (w->long_slip > 0) {
                lvl = s + w->long_slip + 48;
                if (lvl > 192) lvl = 192;
                if (slow != 0) lvl = 0;
            } else {
                lvl = s - w->long_slip * 2 + 48;
                if (lvl > 192) lvl = 192;
            }

            switch (w->surface) {
            case 2:
            case 3:
            case 4:
            case 5: {
                int dust;
#if !defined(VERSION_US) && !defined(VERSION_EU)
                w->skid_volume = 0;
#endif
                dust = lvl + w->ripple_amp / 256;
                lvl += 24;
                lvl += dust;
                if (dust < 64) dust = 0;
                dust_sum += dust;
                if (lvl > 255) {
                    lvl = 255;
                } else if (lvl < 96) {
                    lvl = 0;
                }
                w->smoke = lvl;
#if defined(VERSION_US) || defined(VERSION_EU)
                w->skid_volume = 0;
#endif
                break;
            }
            default:
                if (lvl > 255) {
                    lvl = 255;
                } else if (lvl < 96) {
                    lvl = 0;
                }
#if defined(VERSION_US) || defined(VERSION_EU)
                w->smoke = (lvl * 3) / 4;
                w->skid_volume = lvl;
#else
                w->skid_volume = lvl;
                w->smoke = (lvl * 3) / 4;
#endif
                break;
            }
        }

        if (w->smoke != 0) {
            w->smoke_timer += (w->ripple_amp * *step_time) / 65536;
            if (w->smoke_timer >= 34) {
                w->smoke_timer = 0;
            } else {
                w->smoke = 0;
            }
        } else {
            w->smoke_timer = 34;
        }
    }

    vib = damper_vib + surface_vib;
    if (vib < base_vib) vib = base_vib;
    if (vib < hit_vib) vib = hit_vib;
    vib >>= 4;
    if (vib > 255) vib = 255;
    car->vibration_level = vib;
    car->vibration_on = 0;
    if (car->timer_22 > (frame_rate * 4) / 5) {
        car->vibration_on = 1;
    }

    speed = car->fwd_speed;
    if (speed < 0) speed = -speed;
    speed >>= 10;
    dust_sum = (dust_sum * 8) + speed;
    car->travel += (dust_sum * SCRATCH_STEP_TIME) / 65536;
    if (car->travel > 0x7fffffff) {
        car->travel = 0x7fffffff;
    }
}

void car_wall_hit_response(CarPhys *car)
{
    int nx;
    int nz;
    int dx;
    int dz;
    long long dot_x, dot_z, cross_x, cross_z;
    int px, pz;
    int lim;
    int steer;
    int side;
    int index;
    int other;
    int norm_x, norm_z;
    int gain;
    side = car->edge_side;
    index = car->hit_edge;
    nx = car->hit_normal[1];
    other = 1 - side;
    px = -nx;
    dx = car->edge.pt[side][index].x - car->edge.pt[other][index].x;
    dot_x = (long long)px * dx;
    nz = car->hit_normal[0];
    pz = nz;
    dz = car->edge.pt[side][index].z - car->edge.pt[other][index].z;
    if (dot_x < 0) {
        dot_x += 4095;
    }
    dot_x >>= 12;
    dot_z = (long long)pz * dz;
    if (dot_z < 0) {
        dot_z += 4095;
    }
    norm_z = dot_z >> 12;
    if ((int)dot_x + norm_z > 0) {
        return;
    }
    cross_x = (long long)nz * dx;
    if (cross_x < 0) {
        cross_x += 4095;
    }
    cross_x >>= 12;
    cross_z = (long long)nx * dz;
    if (cross_z < 0) {
        cross_z += 4095;
    }
    norm_z = cross_z >> 12;
    norm_x = (int)cross_x + norm_z;
    gain = frame_rate;
    lim = 4096 / gain;
    steer = norm_x * gain;
    steer /= 2048;
    if (steer > 64) {
        steer = 64;
    } else if (steer < -64) {
        steer = -64;
    }
    car->hit_response = (lim < norm_x || norm_x < -lim) ? steer : 0;
}

/* The race step's collision pass: each car advances by its step delta and
 * slides along any wall it hits, then the car-to-car passes run. */

void car_scale_step_delta(CarPhys *car, int *delta, int factor);

/* Scratchpad: each car's step delta {x, z, height, yaw}. */
#define SCRATCH_STEP_DELTA ((int (*)[4])0x1f8000b4)

#if defined(VERSION_US)
#define start_countdown_seconds g_gtmain_us_countdown_secs
#elif defined(VERSION_EU)
#define start_countdown_seconds g_gtmain_eu_countdown_secs
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern short start_countdown_seconds;
#else
int car_at_line_endpoint(CarPhys *car);
#endif
void car_update_corners(CarPhys *car);
int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx);

int car_advance_check_wall(CarPhys *car, int *delta, int *out_remaining, int mode)
{
    int frac;
    int hit_edge;
    int hit;
    short yaw;

#if defined(VERSION_US) || defined(VERSION_EU)
    hit = 0;
#endif
    car->pos[0] += delta[0];
    car->pos[1] += delta[1];
    car->pos[2] += delta[2];
    yaw = car->yaw + delta[3];
    hit_edge = 0;
    car->yaw = yaw;
    if (yaw >= 0x1000) {
        car->yaw = yaw - 0x1000;
    }
    if (car->yaw < -4095) {
        car->yaw += 0x1000;
    }

    if (mode != ADVANCE_SLIDE) {
        car->edge_side = 1 - car->edge_side;
    }

    car_update_corners(car);

#if defined(VERSION_US) || defined(VERSION_EU)
    if (car->state != CAR_PHYS_INACTIVE && start_countdown_seconds == 0) {
        hit = car_probe_wall_hits(car, &frac, &hit_edge);
    }
#else
    if (car->state != CAR_PHYS_INACTIVE && car_at_line_endpoint(car) == 0) {
        hit = car_probe_wall_hits(car, &frac, &hit_edge);
    } else {
        hit = 0;
    }
#endif

    if (hit == 0) {
        *out_remaining = 0;
        return 0;
    }

    car->hit_edge = hit_edge;
    switch (mode) {
    case ADVANCE_SLIDE:
    case ADVANCE_PUSH:
        car_wall_hit_response(car);
        break;
    case ADVANCE_STEP:
        car->hit_response = 0;
        car_wall_hit_response(car);
        break;
    }

    frac = 0x1000 - frac;
    *out_remaining = frac;

    car->pos[0] -= FMUL(delta[0], frac);
    car->pos[1] -= FMUL(delta[1], frac);
    car->pos[2] -= FMUL(delta[2], frac);
    car->yaw -= (delta[3] * frac) / 4096;
    if (car->yaw >= 0x1000) {
        car->yaw -= 0x1000;
    }
    if (car->yaw < -4095) {
        car->yaw += 0x1000;
    }

    car->pos[0] -= car->hit_normal[1] >> 4;
    car->pos[1] += car->hit_normal[0] >> 4;

    if (mode != ADVANCE_STEP) {
        car_update_corners(car);
    }
    return hit;
}

void car_slide_along_wall(CarPhys *car, int *delta, int remaining, int mode)
{
    int vx;
    int vz;
    int tx;
    int tz;
    int speed;
    int ax;
    int az;
    int lesser;
    int rem;
    int octant_term;

    vx = car->vel[0];
    tx = car->hit_normal[0];
    vz = car->vel[1];
    tz = car->hit_normal[1];
    speed = FMUL(vx, tx) + FMUL(vz, tz);
    car->vel[0] = FMUL(speed, tx);
    car->vel[1] = FMUL(speed, tz);
    if (car->vel[2] > 0x1000) {
        ax = -vx;
        az = -vz;
        if (ax < 0) ax = -ax;
        lesser = ax;
        if (az < 0) az = -az;
        if (az < lesser) lesser = az;
        ax += az;
        octant_term = lesser >> 1;
        ax -= octant_term;
        if (ax > 0) {
            car->vel[2] = FMUL(car->vel[2], (int)(((long long)speed << 12) / ax));
        }
    }
    if (mode != ADVANCE_SLIDE) {
        lesser = vx - car->vel[0];
        az = vz - car->vel[1];
        if (lesser < 0) lesser = -lesser;
        if (az < 0) az = -az;
        ax = lesser;
        if (az < ax) ax = az;
        octant_term = lesser + az;
        ax >>= 1;
        speed = octant_term - ax;
        car->impact = speed * 41 / 4096;
        SCRATCH_STEP_TIME = car->dt;
        car_scale_step_delta(car, delta, remaining);
        car_advance_check_wall(car, delta, &rem, ADVANCE_SLIDE);
    }
}

static void car_update_wall_collision(CarPhys *car, int *delta)
{
    int remaining;
    unsigned char hit;

    hit = car_advance_check_wall(car, delta, &remaining, ADVANCE_STEP);
    car->track_hit = hit;
    if (hit == 0) {
        car->impact = 0;
    } else {
        car->collision_flags |= 1;
        car_slide_along_wall(car, delta, remaining, ADVANCE_STEP);
    }
}


void car_collision_project_corners(CarSlot *cars, int count);
void car_collision_detect_pairs(CarSlot *cars, int count);
void car_collision_reproject_hits(CarSlot *cars, int count);
void car_clear_proximity(CarPhys *car);
int car_update_proximity(CarPhys *a, CarPhys *b);

void update_car_collisions(CarSlot *entries, int count)
{
    int i;
    int j;
    CarPhys *car;

    for (i = 0; i < count; i++) {
        car_clear_proximity(&entries[i].phys);
    }
    for (i = 0; i < count; i++) {
        car_update_wall_collision(&entries[i].phys, SCRATCH_STEP_DELTA[i]);
    }
    car_collision_project_corners(entries, count);
    car_collision_detect_pairs(entries, count);
    car_collision_resolve(entries, count);
    car_collision_reproject_hits(entries, count);
    car_collision_separate(entries, count);
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            car_update_proximity(&entries[i].phys, &entries[j].phys);
        }
    }
    for (i = 0; i < count; i++) {
        car = &entries[i].phys;
        if (car->impact != 0) {
            if (car->impact > 0x1000) {
                car->impact = 0x1000;
            }
            if (car->timer_22 < frame_rate * 3 / 5) {
                car->timer_22 = frame_rate;
            }
        }
    }
}
