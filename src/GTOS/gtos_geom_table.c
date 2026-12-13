#include "wheel_mesh.h"

#define WHEEL_MESH(type, lod, index) static type s_gtos_mesh_##index
#include "wheel_mesh_data.inc"
#undef WHEEL_MESH

void *k_wheel_lod_mesh_table[5] = {
    &s_gtos_mesh_4,
    &s_gtos_mesh_3,
    &s_gtos_mesh_2,
    &s_gtos_mesh_1,
    &s_gtos_mesh_0,
};
