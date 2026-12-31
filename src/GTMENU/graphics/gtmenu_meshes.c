#include "car/wheel_mesh.h"

#define WHEEL_MESH_BILLBOARD k_gtmenu_wheel_mesh_lod4
#define WHEEL_MESH_COARSE k_gtmenu_wheel_mesh_lod3
#define WHEEL_MESH_MEDIUM k_gtmenu_wheel_mesh_lod2
#define WHEEL_MESH_FINE k_gtmenu_wheel_mesh_lod1
#define WHEEL_MESH_FINEST k_gtmenu_wheel_mesh_lod0
#include "car/wheel_mesh_data.inc"
#undef WHEEL_MESH_FINEST
#undef WHEEL_MESH_FINE
#undef WHEEL_MESH_MEDIUM
#undef WHEEL_MESH_COARSE
#undef WHEEL_MESH_BILLBOARD
