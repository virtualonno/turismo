#include "gtmain_internal.h"
#include "sky_model.h"
#include "gt_crt.h"
#include "archive.h"

typedef union {
    struct {
        unsigned int coords : 16;
        unsigned int pageBase : 5;
        unsigned int blendMode : 2;
        unsigned int depth : 2;
    } bits;
    struct {
        unsigned char u, v;
        unsigned short tpage;
    } uv;
} TexturePageUV;

typedef struct {
    unsigned int header[5];
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_uv_padding;
} TexturedTriangle;

typedef struct {
    TexturedTriangle tri;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_uv_padding;
} TexturedFace;

TexturedFace *bind_sky_flat_textures(int *textures, TexturedFace *face, int count, int sides)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned int offset = face->tri.clut * sizeof(*textures);
        int *texture = (int *)(offset + (unsigned int)textures);
        unsigned short *clut = (unsigned short *)tex_slot_clut_ptr(*texture);
        unsigned short *page = (unsigned short *)tex_slot_tpage_ptr(*texture);
        int u = tex_slot_u(*texture);
        int v = tex_slot_v(*texture);

        face->tri.clut = *clut;
        face->tri.uv1.bits.pageBase = *page;
        face->tri.uv1.bits.depth = *page >> 7;
        face->tri.u0 += u;
        face->tri.v0 += v;
        face->tri.uv1.uv.u += u;
        face->tri.uv1.uv.v += v;
        face->tri.u2 += u;
        face->tri.v2 += v;
        if (sides == 4) {
            face->u3 += u;
            face->v3 += v;
        }
        if (sides == 3)
            face = (TexturedFace *)(&face->tri + 1);
        else
            face++;
    }
    return face;
}

typedef struct {
    unsigned int header[5];
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int rgb1;
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int rgb2;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_vertex_uv_padding;
    unsigned int rgb3;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_vertex_uv_padding;
} ShadedFace;

static ShadedFace *bind_sky_shaded_textures(int *textures, ShadedFace *face, int count, int sides)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned int offset = face->clut * sizeof(*textures);
        int *texture = (int *)(offset + (unsigned int)textures);
        unsigned short *clut = (unsigned short *)tex_slot_clut_ptr(*texture);
        unsigned short *page = (unsigned short *)tex_slot_tpage_ptr(*texture);
        int u = tex_slot_u(*texture);
        int v = tex_slot_v(*texture);

        face->clut = *clut;
        face->uv1.bits.pageBase = *page;
        face->uv1.bits.depth = *page >> 7;
        face->u0 += u;
        face->v0 += v;
        face->uv1.uv.u += u;
        face->uv1.uv.v += v;
        face->u2 += u;
        face->v2 += v;
        if (sides == 4) {
            face->u3 += u;
            face->v3 += v;
        }
        /* This binder steps by the flat packet strides, not the shaded
         * sizes used when allocating the lists in init_sky_model. */
        if (sides == 3)
            face = (ShadedFace *)((TexturedTriangle *)face + 1);
        else
            face = (ShadedFace *)((TexturedFace *)face + 1);
    }
    return face;
}

SkyModel *g_gtmain_active_sky_model = 0;

void init_sky_model(SkyModel *data)
{
    int textures[256];
    char name[17];
    unsigned char *base = (unsigned char *)(data + 1);
    TexturedFace *face;
    ShadedFace *shaded;
    int prefix, size, count, i;

    g_gtmain_active_sky_model = data;
    data->verts = (SVECTOR *)base;
    base = (unsigned char *)(data->verts + data->num_verts);
    data->lists[0] = base;
    {
        int s = 0;
        s += data->num_f3 * 28;
        s += data->num_f4 * 32;
        s += data->num_g3 * 36;
        s += data->num_g4 * 44;
        prefix = s;
        s += data->num_ft3 * sizeof(TexturedTriangle);
        s += data->num_ft4 * sizeof(TexturedFace);
        s += data->num_gt3 * 48;
        s += data->num_gt4 * sizeof(ShadedFace);
        size = s;
    }
    base += size;
    data->lists[1] = base;
    base += size;
    count = *(int *)base;
    base += 4;
    for (i = 0; i < count; i++) {
        name[16] = '\0';
        crt_strlcpy((int)name, (int)base, 16);
        base += 16;
        textures[i] = tex_table_find(name);
    }
    for (i = 0; i < 2; i++) {
        face = bind_sky_flat_textures(textures, (TexturedFace *)(prefix + data->lists[i]), data->num_ft3, 3);
        face = bind_sky_flat_textures(textures, face, data->num_ft4, 4);
        shaded = bind_sky_shaded_textures(textures, (ShadedFace *)face, data->num_gt3, 3);
        bind_sky_shaded_textures(textures, shaded, data->num_gt4, 4);
    }
}

int loaded_sky = -1;

void reset_loaded_sky(void)
{
    loaded_sky = -1;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#include "archive_io.h"
#include "paired_archive.h"
int find_sky_file_west(void);
void init_sky_model(SkyModel *data);
#endif

#ifdef VERSION_US
extern char g_gtmain_us_sky_resource_buf[];
extern char g_gtmain_us_load_scratch_buf[];

void load_sky(int index)
{
    int offset;
    ArchivePairLoad load;
    ArchivePairLoad *desc;
    int file;
    PairedArchive *table;
    int resource;

    if (loaded_sky != index) {
        loaded_sky = index;
        desc = &load;
        file = find_sky_file_west();
        table = (PairedArchive *)g_gtmain_us_load_scratch_buf;
        table = (PairedArchive *)archive_read_header((char *)file, &offset, table, 0x1000);
        archive_select_pair(desc, table, index);
        resource = (int)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 1, g_gtmain_us_load_scratch_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims((struct TexList *)resource);
        init_sky_model((SkyModel *)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 0, g_gtmain_us_sky_resource_buf, 0));
    }
}
#endif

#ifdef VERSION_EU
extern char g_gtmain_eu_sky_resource_buf[];
extern char g_gtmain_eu_load_scratch_buf[];

void load_sky(int index)
{
    int offset;
    ArchivePairLoad load;
    ArchivePairLoad *desc;
    int file;
    PairedArchive *table;
    int resource;

    if (loaded_sky != index) {
        loaded_sky = index;
        desc = &load;
        file = find_sky_file_west();
        table = (PairedArchive *)g_gtmain_eu_load_scratch_buf;
        table = (PairedArchive *)archive_read_header((char *)file, &offset, table, 0x1000);
        archive_select_pair(desc, table, index);
        resource = (int)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 1, g_gtmain_eu_load_scratch_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims((struct TexList *)resource);
        init_sky_model((SkyModel *)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 0, g_gtmain_eu_sky_resource_buf, 0));
    }
}
#endif
