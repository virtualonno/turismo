#include "wheel_mesh.h"

#define WHEEL_MESH(type, lod, index) type k_gtmenu_wheel_mesh_lod##lod
#include "wheel_mesh_data.inc"
#undef WHEEL_MESH
