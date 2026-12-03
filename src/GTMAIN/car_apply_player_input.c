#include "gtmain_internal.h"

struct CarInputCfgView {
    unsigned char lead_padding[0x36];
    short f36;
    unsigned char f38[0x24];
    short f5c;
    unsigned char pad5e[0xa4];
    unsigned short f102;
    unsigned char before_drive_flag_padding[0x31f];
    unsigned char f423;
    unsigned char before_clutch_rpm_padding[4];
    unsigned short f428;
};

struct CarInputPhysState {
    unsigned char lead_padding[0x0c];
    unsigned short f0c;
    short f0e;
    short f10;
    unsigned short f12;
    short f14;
    unsigned short f16;
    unsigned short f18;
    short f1a;
    unsigned char pad1c[8];
    short f24;
    short f26;
    unsigned char before_steer_limits_padding[0x0c];
    short f34;
    short f36;
    unsigned char before_cfg_padding[0x15c];
    struct CarInputCfgView sub;
    unsigned char pad5be[0xda];
    unsigned char f698;
    unsigned char before_clutch_padding[2];
    unsigned char f69b;
    short f69c;
    unsigned char pad69e[2];
    unsigned char drive_mode;
    unsigned char before_fwd_speed_padding[0x1b];
    int fwd_speed;
    unsigned char before_slip_angle_padding[0x0c];
    short front_slip_angle;
};

struct CarControllerInput {
    unsigned short flags;
    short steer;
    short brake;
    short accel;
    unsigned char f8;
    signed char f9;
    signed char fa;
};

extern int g_gtmain_steer_spring_gain_q12;
extern int g_gtmain_steer_damper_gain_q12;
extern int g_gtmain_steer_return_gain_q12;
static short k_gtmain_analog_steer_curve_xs[10] = { 0x0000, 0x0200, 0x0400, 0x0600, 0x0800, 0x0a00, 0x0c00, 0x0e00, 0x1000, 0 };
static short k_gtmain_analog_steer_curve_ys[10] = { 0x0000, 0x06b8, 0x0a28, 0x0c58, 0x0db6, 0x0e92, 0x0f28, 0x0f8c, 0x1000, 0 };
struct SteerResponseCurve { int count; short *x; short *y; };
static struct SteerResponseCurve k_gtmain_analog_steer_curve = { 9, k_gtmain_analog_steer_curve_xs, k_gtmain_analog_steer_curve_ys };
short g_gtmain_throttle_rise_rate[2] = { 4096, 4096 };
short g_gtmain_throttle_fall_rate[2] = { 4096, 4096 };
short g_gtmain_brake_rise_rate[2] = { 1024, 1024 };
short g_gtmain_brake_fall_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_rise_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_fall_rate[2] = { 4096, 4096 };

int curve_table_lookup();

void car_apply_player_input(struct CarInputPhysState *car, struct CarControllerInput *input, unsigned char *out, int rate_idx)
{
    struct CarInputCfgView *sub;
    short slip_angle;
    int spd;
    short max_steer;
    short lim;

    spd = 0;
    slip_angle = car->front_slip_angle;
    sub = &car->sub;

    if (car->fwd_speed > 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int t = car->fwd_speed * 461;
        if (t < 0) t += 4095;
        spd = t >> 12;
#else
        spd = car->f24 << 7;
#endif
        if (spd > 32767) {
            spd = 32767;
        }
    }

    max_steer = ((short (*)(void *, short))curve_table_lookup)(sub->f38, (short)spd);
    lim = sub->f5c;
    if (max_steer < lim) {
        lim = max_steer;
    }

    if (car->fwd_speed <= 0x855b || (-lim <= slip_angle && lim >= slip_angle)) {
        car->f36 = max_steer;
        car->f34 = -max_steer;
    } else if (slip_angle > 0) {
        car->f36 = slip_angle;
        if (car->f36 > sub->f36) {
            car->f36 = sub->f36;
        }
        car->f34 = -max_steer;
    } else if (slip_angle < 0) {
        car->f36 = max_steer;
        car->f34 = slip_angle;
        if (car->f34 < -sub->f36) {
            car->f34 = -sub->f36;
        }
    }

    if ((input->flags & 1) == 0) {
        short target;
        int acc;
        int next_steer;

        if (input->steer > 0) {
            target = car->f36;
        } else if (input->steer < 0) {
            target = car->f34;
        } else {
            target = 0;
        }

        {
            int spring_term = (target - car->f0e) * g_gtmain_steer_spring_gain_q12;
            int damper_term;
            if (spring_term < 0) spring_term += 4095;
            spring_term >>= 12;
            damper_term = car->f1a * g_gtmain_steer_damper_gain_q12;
            if (damper_term < 0) damper_term += 4095;
            acc = spring_term - (damper_term >> 12);
        }
        if (target == 0) {
            int return_term = car->f0e * g_gtmain_steer_return_gain_q12;
            if (return_term < 0) return_term += 4095;
            acc -= return_term >> 12;
        }
        {
            int d1 = acc * *(volatile int *)0x1f800000;
            int d2, prev;
            if (d1 < 0) d1 += 65535;
            car->f1a += d1 >> 16;
            d2 = car->f1a * *(volatile int *)0x1f800000;
            prev = car->f0e;
            if (d2 < 0) d2 += 65535;
            next_steer = prev + (d2 >> 16);
        }
        if ((target > 0 && target < next_steer) || (target < 0 && next_steer < target) ||
            (car->f0e < target && next_steer >= target) || (car->f0e > target && next_steer <= target)) {
            car->f0e = target;
            car->f1a = 0;
        } else {
            car->f0e = next_steer;
        }
    } else {
        int st;
        if (input->flags & 8) {
            st = input->steer;
            if (st < 0) {
                st = -st;
            }
            st = (short)curve_table_lookup(&k_gtmain_analog_steer_curve, (short)st);
            if (input->steer < 0) {
                st = -st;
            }
        } else {
            st = input->steer * input->steer;
            if (st < 0) st += 4095;
            st >>= 12;
            if (input->steer < 0) {
                st = -st;
            }
        }
        if (st >= 0) {
            int r = car->f36 * st;
            if (r < 0) r += 4095;
            car->f0e = r >> 12;
        } else {
            int r = car->f34 * -st;
            if (r < 0) r += 4095;
            car->f0e = r >> 12;
        }
    }

    if ((input->flags & 2) == 0) {
        if (input->f9 != 0 && car->f0c == 0) {
            out[0] = 1;
            car->f10 += g_gtmain_throttle_rise_rate[rate_idx];
            if (car->f10 > 4096) {
                car->f10 = 4096;
            }
        } else {
            out[0] = 0;
            if (input->accel != 0) {
                car->f10 += g_gtmain_throttle_rise_rate[rate_idx];
                if (car->f10 > 4096) {
                    car->f10 = 4096;
                }
            } else {
                car->f10 -= g_gtmain_throttle_fall_rate[rate_idx];
                if (car->f10 < 0) {
                    car->f10 = 0;
                }
            }
        }
    } else {
        if (input->f9 != 0) {
            out[0] = 1;
            car->f10 = 4096;
        } else {
            out[0] = 0;
            car->f10 = input->accel;
        }
        if (car->f10 != 0) {
            car->f10 = (car->f10 * 3584) / 4096 + 512;
        }
    }

    if ((input->flags & 4) == 0) {
        if (input->brake != 0) {
            car->f14 += g_gtmain_brake_rise_rate[rate_idx];
            if (car->f14 > 4096) {
                car->f14 = 4096;
            }
        } else {
            car->f14 -= g_gtmain_brake_fall_rate[rate_idx];
            if (car->f14 < 0) {
                car->f14 = 0;
            }
        }
    } else {
        car->f14 = input->brake;
        if (car->f14 != 0) {
            car->f14 = (car->f14 * 3584) / 4096 + 512;
        }
    }

    if (car->f0c == 0) {
        out[2] = input->f8;
    } else {
        out[2] = 0;
    }

    if (input->fa != 0) {
        car->f69c += g_gtmain_handbrake_rise_rate[rate_idx];
        if (car->f69c > 4096) {
            car->f69c = 4096;
        }
    } else {
        car->f69c -= g_gtmain_handbrake_fall_rate[rate_idx];
        if (car->f69c < 0) {
            car->f69c = 0;
        }
    }

    if (car->f698 == 0 && car->f0c == 0 && car->drive_mode != 7 && (sub->f423 != 1 || car->f69c != 4096)) {
        if (car->f69b == 0) {
            out[1] = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
            if (car->f14 != 4096 && (car->f26 > sub->f428 || car->fwd_speed < -11380 || car->fwd_speed > 11380)) {
                out[1] = 1;
            }
#else
            if (car->f14 != 4096 && car->f26 > sub->f428) {
                out[1] = 1;
            }
#endif
        } else {
            out[1] = 1;
            if (car->f26 < sub->f102) {
                out[1] = 0;
            }
        }
    } else {
        out[1] = 0;
    }
}
