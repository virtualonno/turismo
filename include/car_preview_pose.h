#ifndef CAR_PREVIEW_POSE_H
#define CAR_PREVIEW_POSE_H

/* The model approaches the viewer for 120 frames, then optionally spins in place. */
struct CarPreviewPose {
    short rx, ry, rz, pad;
    int x, y, z;
    short approach_frames;
};

#endif
