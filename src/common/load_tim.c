/* Loads a TIM's image and CLUT into VRAM; -1 keeps the position or size the TIM gives. */

typedef struct TimBlock TimBlock;
int load_tim_block(TimBlock *block, int xy, int wh);

void load_tim(void *tim, int clut_xy, int clut_wh, int image_xy, int image_wh, int image_first)
{
    char *image;
    char *clut;

    if (!(((int *)tim)[1] & 8)) {
        image = (char *)tim + 8;
        load_tim_block((TimBlock *)(void *)image, image_xy, -1);
    } else {
        clut = (char *)tim + 8;
        image = clut + ((int *)tim)[2];
        if (image_first == 0) {
            load_tim_block((TimBlock *)(void *)clut, clut_xy, clut_wh);
            load_tim_block((TimBlock *)(void *)image, image_xy, image_wh);
        } else {
            load_tim_block((TimBlock *)(void *)image, image_xy, image_wh);
            load_tim_block((TimBlock *)(void *)clut, clut_xy, clut_wh);
        }
    }
}
