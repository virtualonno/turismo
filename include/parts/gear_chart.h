#ifndef GEAR_CHART_H
#define GEAR_CHART_H

/* Each gear's rpm and speed range, as build_gear_chart lays them out. */
typedef struct GearChart {
    int num_gears;
    unsigned short rpm_lo[7];
    unsigned short rpm_hi[7];
    unsigned short speed_lo[7];
    unsigned short speed_hi[7];
} GearChart;

/* Axis scaling parameters shared by gear, dyno, and line chart drawers. */
struct ChartScale {
    short sx;
    short sy;
    short dx;
    short dy;
};


struct Transmission;
struct EngineCurve;
struct GearChart;
extern void build_gear_chart(struct Transmission *, struct EngineCurve *, struct GearChart *);

#endif
