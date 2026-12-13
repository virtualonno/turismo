#ifndef CAR_MODEL_LOAD_H
#define CAR_MODEL_LOAD_H

typedef struct {
    unsigned char data[32];
} CarAssetTexBlock;

/* Car model and texture load slot shared across race and menu screens. */
typedef struct {
    unsigned short id;
    unsigned char color;
    unsigned char color_align_padding;
    unsigned short pal_idx;
    unsigned short tex_idx;
    void *model_ptr;
    CarAssetTexBlock blk0;
    CarAssetTexBlock blk1;
} CarModelLoadEntry;

/* Loaded car texture archive header (32-byte header followed by two 32-byte metadata blocks). */
typedef struct {
    unsigned char lead_padding[32];
    CarAssetTexBlock blk0;
    CarAssetTexBlock blk1;
} CarTexFile;

/* VRAM halfwords following the header: a texture page and one CLUT per paint. */
typedef struct CarTexture {
    CarTexFile header;
    unsigned short image[256][64];
    unsigned short clut[0][4][64];
} CarTexture;

void load_texture_page(CarTexture *data, int tpage);
void load_car_clut(CarTexture *data, int clut, int index);

#endif /* CAR_MODEL_LOAD_H */
