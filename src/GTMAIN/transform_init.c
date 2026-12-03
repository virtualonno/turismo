/* Resets a render pose to the origin with an identity rotation. */
#include "car_pose.h"
#include "gt_crt.h"


void transform_init(RenderPose *pose)
{
    crt_memset(pose, 0, sizeof(RenderPose));
    pose->m[0][0] = 0x1000;
    pose->m[1][1] = 0x1000;
    pose->m[2][2] = 0x1000;
}
