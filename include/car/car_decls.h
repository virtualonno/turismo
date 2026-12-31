#ifndef GT_CAR_DECLS_H
#define GT_CAR_DECLS_H

#include "car/car_model_load.h"
#include "car/car_model_render.h"

struct CarSpec;
struct CarColor {
    unsigned char color;
    signed char code;
};
struct CarColorTable {
    unsigned char count;
    struct CarColor entries[1];
};
struct CarPreviewPose {
    short rx, ry, rz;
    int x, y, z;
    short approach_frames;
};

/* A car's colour table: count, then that many pairs of a colour number and its code character. */
extern void *copy_car_base_spec(struct CarSpec *dst, const void *src);
extern unsigned int k_gtmain_part_cmd_adjustment[7];
extern unsigned int k_gtmain_part_cmd_brakes[4];
extern unsigned int k_gtmain_part_cmd_clutch[7];
extern unsigned int k_gtmain_part_cmd_driveshaft[4];
extern unsigned int k_gtmain_part_cmd_flywheel[5];
extern unsigned int k_gtmain_part_cmd_gearbox[2];
extern unsigned int k_gtmain_part_cmd_lightweight[2];
extern unsigned int k_gtmain_part_cmd_racing_mod[6];
extern unsigned int k_gtmain_part_cmd_suspension[11];
extern unsigned int k_gtmain_part_cmd_tires[5];
extern int car_file_base;
extern int car_assign_asset_slots(CarModelLoadEntry *slots, int count, int *ids, int *tags, int *id_count, int *tag_count);
extern int load_car_slots(CarModelLoadEntry *slots, int count, void **bufs, void *tex_buf);
extern int car_matches_race_filter(const unsigned short *car, int field, int value);
extern const unsigned short k_gtmain_car_vram_clut_coords[14];
extern const unsigned short k_gtmain_car_vram_tex_slots[6];
extern const unsigned short *g_gtmenu_carinfo_more_car;
extern short g_gtmenu_carinfo_more_option;
extern void car_model_relocate(char *base, unsigned int clut);
/* The model approaches the viewer for 120 frames, then optionally spins in place. */
extern void car_wheels_render(void *ctx, WheelSpec *spec, int bank_in, int steer, int spin);
extern int draw_car_body_3d(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod);
extern void draw_car_wheels_3d(CarBodyRenderCtx *ctx, WheelSpec *spec, int bank_in, int steer, int spin);
extern int carcade_poll_player_load(int player);
extern void draw_car_wheel(WheelMeshRenderCtx *ctx, int scale, int model_idx);
extern int g_gtmain_car_tex_file_id_base;
extern void wheel_mesh_render(WheelMeshRenderCtx *ctx, int scale, int model_idx);


struct Model;
struct ModelClippedRenderCtx;
struct ModelRenderCtx;
extern int car_body_render(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod);
extern int load_car_models(CarModelLoadEntry *entries, int count, void **bufs, void *tex_stage_buf);
extern void model_draw_clipped(struct Model *model, struct ModelClippedRenderCtx *ctx);
extern void model_draw_unclipped(struct Model *model, struct ModelRenderCtx *ctx_arg);
void model_set_relocate(char *base, unsigned int clut);

#endif
