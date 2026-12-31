#include "graphics/gt_render.h"
#include "physics/engine_curve.h"
#include "../gtmain_domain_decls.h"

enum {
    CAR_LAYOUT_FR = 0,
    CAR_LAYOUT_FF = 1,
    CAR_LAYOUT_4WD = 2,
    CAR_LAYOUT_MR = 3
};

enum {
    AWD_FRONT_BIAS = 0,
    AWD_REAR_BIAS_A = 1,
    AWD_REAR_BIAS_B = 2,
    AWD_ACTIVE_SPLIT = 3
};

enum {
    DRIVE_TYPE_RWD = 0,
    DRIVE_TYPE_FWD = 1,
    DRIVE_TYPE_AWD_FRONT = 2,
    DRIVE_TYPE_AWD_REAR = 3,
    DRIVE_TYPE_AWD_ACTIVE = 4
};

struct LinearCurve;
/* Derives Q12 total gear ratios, tire radii, reciprocal drivetrain inertia per gear, and auto-shift RPM thresholds from car specs. */
void car_build_transmission(TransmissionCarSpec *car, Transmission *trans, EngineCurve *eng, int unused)
{
    int i;
    int j;
    int k;
    int r;
    int aspect;
    int wheel_inert;
    int max_trq;

    switch (car->drivetrain) {
    case CAR_LAYOUT_FR:
    case CAR_LAYOUT_MR:
        trans->drive_type = DRIVE_TYPE_RWD;
        trans->rear_drive = 1;
        trans->torque_split = 0;
        break;
    case CAR_LAYOUT_FF:
        trans->drive_type = DRIVE_TYPE_FWD;
        trans->rear_drive = 0;
        trans->torque_split = 0;
        break;
    case CAR_LAYOUT_4WD:
        switch (car->awd_type) {
        case AWD_FRONT_BIAS:
            trans->drive_type = DRIVE_TYPE_AWD_FRONT;
            trans->rear_drive = 0;
            break;
        case AWD_REAR_BIAS_A:
        case AWD_REAR_BIAS_B:
            trans->drive_type = DRIVE_TYPE_AWD_REAR;
            trans->rear_drive = 1;
            break;
        case AWD_ACTIVE_SPLIT:
            trans->drive_type = DRIVE_TYPE_AWD_ACTIVE;
            trans->rear_drive = 1;
            break;
        }
        trans->torque_split = (car->front_torque_split << 12) / 100;
        break;
    }

    trans->num_gears = car->num_gears;
    for (i = 0; i <= trans->num_gears; i++) {
        trans->total_ratio[i] =
            ((long long)car->gear_ratios[i] * ((long long)car->final_drive << 12)) / 1000000;
    }

    trans->tire_width_m[0] = ((car->tire_width[0] * 10 + 5) * 4096) / 1000;
    r = (car->rim_inch[0] * 127 * 8192) / 20000;
    aspect = car->tire_aspect[0] * 5;
    trans->tire_radius[0] = r + (trans->tire_width_m[0] * aspect) / 100;

    trans->tire_width_m[1] = ((car->tire_width[1] * 10 + 5) * 4096) / 1000;
    r = (car->rim_inch[1] * 127 * 8192) / 20000;
    aspect = car->tire_aspect[1] * 5;
    trans->tire_radius[1] = r + (trans->tire_width_m[1] * aspect) / 100;

    trans->inv_tire_radius[0] = 0x1000000 / trans->tire_radius[0];
    trans->inv_tire_radius[1] = 0x1000000 / trans->tire_radius[1];

    for (j = 0; j < 2; j++) {
        int v;
        if (j == 0) {
            v = car->wheel_inertia_raw[0];
            v -= 12;
        } else {
            v = car->wheel_inertia_raw[1];
            v -= 12;
        }
        if (v <= 0) {
            v = 1;
        }
        trans->wheel_inertia[j] = v;
    }

    trans->inv_flywheel_inertia = 0x0feb0000 / (car->flywheel_inertia * 4);

    wheel_inert = 0;
    switch (trans->drive_type) {
    case DRIVE_TYPE_FWD:
    case DRIVE_TYPE_AWD_FRONT:
        wheel_inert = trans->wheel_inertia[0];
        break;
    case DRIVE_TYPE_RWD:
    case DRIVE_TYPE_AWD_REAR:
    case DRIVE_TYPE_AWD_ACTIVE:
        wheel_inert = trans->wheel_inertia[1];
        break;
    }

    for (i = 0; i <= trans->num_gears; i++) {
        long long p = (long long)(car->flywheel_inertia << 12) * trans->total_ratio[i];
        int scaled;
        int denom;
        if (p < 0) {
            p += 4095;
        }
        scaled = (int)(p >> 12);
        denom = (wheel_inert << 10) + scaled / 100;
        trans->inv_inertia[i] = (long long)0x1000000 / denom;
    }

    for (k = 0; k < 2; k++) {
        Transmission *tp = (Transmission *)((k << 1) + (unsigned long)trans);
        long long w = tp->wheel_inertia[0];
        long long sq = (long long)tp->inv_tire_radius[0] * tp->inv_tire_radius[0];
        short *dst = &tp->wheel_eff_mass[0];
        long long p;
        if (sq < 0) {
            sq += 4095;
        }
        p = w * (int)(sq >> 12);
        if (p < 0) {
            p += 4095;
        }
        *dst = (short)(p >> 12);
    }

    trans->shift_down_base = car->shift_rpm_lo * 10;
    trans->max_shift_rpm = car->shift_rpm_hi * 100;
    {
        int i2;
        max_trq = 0;
        for (i2 = 0; i2 < eng->count; i2++) {
            int trq = curve_eval_i32((struct LinearCurve *)eng, eng->xs[i2]);
            if (max_trq < trq) {
                max_trq = trq;
            }
        }
    }
    trans->peak_torque_limit = (max_trq * 15) / 10;
    trans->drivetrain_torque_scale = (car->drivetrain_drag_torque * 160564) / 4096;

    for (i = 0; i <= trans->num_gears; i++) {
        switch (trans->drive_type) {
        case DRIVE_TYPE_RWD:
        case DRIVE_TYPE_AWD_REAR:
        case DRIVE_TYPE_AWD_ACTIVE:
            trans->speed_factor[i] =
                ((long long)trans->total_ratio[i] << 12) / ((trans->tire_radius[1] * 25736) / 4096);
            break;
        case DRIVE_TYPE_FWD:
        case DRIVE_TYPE_AWD_FRONT:
            trans->speed_factor[i] =
                ((long long)trans->total_ratio[i] << 12) / ((trans->tire_radius[0] * 25736) / 4096);
            break;
        }
    }

    if (eng->min_rpm >= trans->shift_down_base - 500) {
        trans->shift_down_base = eng->min_rpm + 500;
    }
    if (trans->max_shift_rpm >= eng->max_rpm - 500) {
        trans->max_shift_rpm = eng->max_rpm - 500;
    }

    for (i = 1; i < trans->num_gears; i++) {
        long long p;
        int rpm;

        trans->gear_shift_up[i - 1] = trans->max_shift_rpm;
        p = (long long)((trans->max_shift_rpm << 12) / 60) *
            (int)(((long long)trans->total_ratio[i + 1] << 12) / trans->total_ratio[i]);
        if (p < 0) {
            p += 4095;
        }
        rpm = ((int)(p >> 12) * 60) / 4096;
        if (trans->shift_down_base + 1000 < rpm) {
            trans->gear_shift_down[i - 1] = rpm - 500;
        } else {
            trans->gear_shift_down[i - 1] = trans->shift_down_base + 500;
        }
    }
}
