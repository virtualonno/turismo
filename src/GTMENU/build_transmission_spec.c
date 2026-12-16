#include "gt_render.h"
#include "engine_curve.h"
#include "build_transmission_spec.h"
#include "dyno_gear_chart.h"


enum {
    CAR_DRIVETRAIN_FR = 0,
    CAR_DRIVETRAIN_FF = 1,
    CAR_DRIVETRAIN_4WD = 2,
    CAR_DRIVETRAIN_MR = 3
};

enum {
    CAR_AWD_FRONT_BIAS = 0,
    CAR_AWD_REAR_BIAS = 1,
    CAR_AWD_REAR_BIAS_ALT = 2,
    CAR_AWD_VARIABLE = 3
};

enum {
    TRANS_DRIVE_RWD = 0,
    TRANS_DRIVE_FWD = 1,
    TRANS_DRIVE_AWD_FRONT = 2,
    TRANS_DRIVE_AWD_REAR = 3,
    TRANS_DRIVE_AWD_VARIABLE = 4
};

/* Computes Q12 total gear ratios, front/rear tire radii, per-gear reciprocal drivetrain inertia, and shift RPM thresholds for menu dyno previews. */
void build_transmission_spec(TransmissionCarSpec *car, Transmission *trans, EngineCurve *eng, int unused)
{
    int i;
    int j;
    int k;
    int r;
    int aspect;
    int wheel_inert;
    int max_trq;

    switch (car->drivetrain) {
    case CAR_DRIVETRAIN_FR:
    case CAR_DRIVETRAIN_MR:
        trans->drive_type = TRANS_DRIVE_RWD;
        trans->rear_drive = 1;
        trans->torque_split = 0;
        break;
    case CAR_DRIVETRAIN_FF:
        trans->drive_type = TRANS_DRIVE_FWD;
        trans->rear_drive = 0;
        trans->torque_split = 0;
        break;
    case CAR_DRIVETRAIN_4WD:
        switch (car->awd_type) {
        case CAR_AWD_FRONT_BIAS:
            trans->drive_type = TRANS_DRIVE_AWD_FRONT;
            trans->rear_drive = 0;
            break;
        case CAR_AWD_REAR_BIAS:
        case CAR_AWD_REAR_BIAS_ALT:
            trans->drive_type = TRANS_DRIVE_AWD_REAR;
            trans->rear_drive = 1;
            break;
        case CAR_AWD_VARIABLE:
            trans->drive_type = TRANS_DRIVE_AWD_VARIABLE;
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
    case TRANS_DRIVE_FWD:
    case TRANS_DRIVE_AWD_FRONT:
        wheel_inert = trans->wheel_inertia[0];
        break;
    case TRANS_DRIVE_RWD:
    case TRANS_DRIVE_AWD_REAR:
    case TRANS_DRIVE_AWD_VARIABLE:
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
        Transmission *tp = (Transmission *)((k << 1) + (int)trans);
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
            int trq = eval_engine_curve(eng, eng->xs[i2]);
            if (max_trq < trq) {
                max_trq = trq;
            }
        }
    }
    trans->peak_torque_limit = (max_trq * 15) / 10;
    trans->drivetrain_torque_scale = (car->drivetrain_drag_torque * 160564) / 4096;

    for (i = 0; i <= trans->num_gears; i++) {
        switch (trans->drive_type) {
        case TRANS_DRIVE_RWD:
        case TRANS_DRIVE_AWD_REAR:
        case TRANS_DRIVE_AWD_VARIABLE:
            trans->speed_factor[i] =
                ((long long)trans->total_ratio[i] << 12) / ((trans->tire_radius[1] * 25736) / 4096);
            break;
        case TRANS_DRIVE_FWD:
        case TRANS_DRIVE_AWD_FRONT:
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
