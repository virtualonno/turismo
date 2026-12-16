#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "tim_block.h"
#include "upload_tim_block.h"

int upload_tim_block(TimBlock *block, int xy, int wh)
{
#include "load_tim_block.inc"
}
