#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "graphics/tim_block.h"
#include "graphics/graphics_decls.h"

#define LOAD_TIM_BLOCK_FN upload_tim_block
#include "graphics/load_tim_block.inc"
#undef LOAD_TIM_BLOCK_FN
