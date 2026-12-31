#include "car/wheel_mesh.h"

#define WHEEL_MESH_STATIC
#define WHEEL_MESH_BILLBOARD s_gtos_mesh_0
#define WHEEL_MESH_COARSE s_gtos_mesh_1
#define WHEEL_MESH_MEDIUM s_gtos_mesh_2
#define WHEEL_MESH_FINE s_gtos_mesh_3
#define WHEEL_MESH_FINEST s_gtos_mesh_4
#include "car/wheel_mesh_data.inc"
#undef WHEEL_MESH_FINEST
#undef WHEEL_MESH_FINE
#undef WHEEL_MESH_MEDIUM
#undef WHEEL_MESH_COARSE
#undef WHEEL_MESH_BILLBOARD
#undef WHEEL_MESH_STATIC

void *k_wheel_lod_mesh_table[5] = {
    &s_gtos_mesh_4,
    &s_gtos_mesh_3,
    &s_gtos_mesh_2,
    &s_gtos_mesh_1,
    &s_gtos_mesh_0,
};
