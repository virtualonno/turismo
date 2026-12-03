/* MDEC still-image loader and input-done callback for menu screens. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "heap.h"
#include "gtmenu_internal.h"

void DecDCTReset(int);
int DecDCTBufSize(void *);
void DecDCTin(void *, int);
void DecDCTout(void *, int);
void DecDCToutSync(int);
void DecDCTinCallback(void (*)(void));

void mdec_in_done_cb(void)
{
    DecDCTinCallback(0);
    DecDCToutSync(0);
}

int load_mdec_image(void *path, RECT *rect)
{
    RECT r1;
    RECT r2;
    void *file_buf;
    void *vlc_buf;
    unsigned char *img_buf;
    int img_words;
    int end_x;
    unsigned char *p;

    r2.x = rect->x;
    r2.y = rect->y;
    r2.w = 16;
    r2.h = rect->h;
    r1 = r2;
    if (rect->w < 16) {
        rect->w = 16;
        r1.w = 16;
    }
    if (rect->h < 256) {
        rect->h = 256;
        r1.h = 256;
    }
    file_buf = menu_img_load(path);
    if (file_buf == 0) {
        return 1;
    }
    vlc_buf = heap_alloc(DecDCTBufSize(file_buf) * 4 + 256);
    if (vlc_buf == 0) {
        heap_free(file_buf);
        return 2;
    }
    img_words = (rect->w * rect->h) / 2;
    img_buf = (unsigned char *)heap_alloc(img_words * 4);
    if (img_buf == 0) {
        heap_free(vlc_buf);
        heap_free(file_buf);
        return 3;
    }
    DecDCTinCallback(mdec_in_done_cb);
    mdec_vlc_decode(file_buf, vlc_buf);
    DecDCTReset(1);
    DecDCTin(vlc_buf, 0);
    heap_free(file_buf);
    DecDCTout(img_buf, img_words);
    DecDCToutSync(0);
    end_x = rect->x + rect->w;
    p = img_buf;
    while (r1.x < end_x) {
        LoadImage(&r1, p);
        r1.x += 16;
        p += rect->h * 32;
    }
    DrawSync(0);
    heap_free(img_buf);
    heap_free(vlc_buf);
    return 0;
}
