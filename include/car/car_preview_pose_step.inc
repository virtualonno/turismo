#ifdef CAR_PREVIEW_POSE_STEP_STATIC
static
#endif
void CAR_PREVIEW_POSE_STEP_FN(struct CarPreviewPose *obj, int spin)
{
    if (obj->approach_frames > 0) {
        obj->rx = (obj->rx + 24) & 0xfff;
        obj->ry = (obj->ry + 20) & 0xfff;
        obj->rz = obj->rz & 0xfff;
        obj->approach_frames--;
        obj->x = obj->x;
        obj->y -= 100;
        obj->z += 7200;
    } else if (spin != 0) {
        obj->ry = (obj->ry + 12) & 0xfff;
    }
}
