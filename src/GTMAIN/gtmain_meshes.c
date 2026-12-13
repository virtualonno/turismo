#include "wheel_mesh.h"

#define WHEEL_MESH(type, lod, index) static type s_gtmain_mesh_##index
#include "wheel_mesh_data.inc"
#undef WHEEL_MESH

void *k_wheel_lod_mesh_table[5] = {
    &s_gtmain_mesh_4,
    &s_gtmain_mesh_3,
    &s_gtmain_mesh_2,
    &s_gtmain_mesh_1,
    &s_gtmain_mesh_0,
};
