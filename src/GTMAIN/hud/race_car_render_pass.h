#ifndef GTMAIN_RACE_CAR_RENDER_PASS_H
#define GTMAIN_RACE_CAR_RENDER_PASS_H

#include "camera/camera_view.h"
#include "graphics/gt_render.h"

/* Scratchpad draw pass header shared by race and rear-view mirror car rendering. */
typedef struct RaceCarRenderPass {
    RenderCtx render;
    ScratchSubdivHead subdiv_hdr;
    ScratchSubdivVert *subdiv_stk[25];
    ScratchSubdivVert subdiv_v[35];
    ObjXform obj_xf;
    unsigned int uv_clut_base;
    short image;
    int count;
    char pad_1[0xc];
    int base;
} RaceCarRenderPass;

#endif /* GTMAIN_RACE_CAR_RENDER_PASS_H */
