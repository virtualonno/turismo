#include "course_data.h"
#include "race_camera.h"
#include "track_node.h"
#include "gtmain_internal.h"

/* The course sector that holds the starting grid's origin. */

int grid_course_sector(void)
{
    return find_course_sector(course_grid_origin());
}

/* The starting grid's slot positions in the course data. */

int *course_grid_pos(int slot)
{
    return g_gtmain_course_data_ptr->grid_pos[slot];
}

/* The starting grid's origin in the course data. */

int *course_grid_origin(void)
{
    return g_gtmain_course_data_ptr->grid_origin;
}

/* The starting grid's heading in the course data. */

int course_grid_angle(void)
{
    return g_gtmain_course_data_ptr->grid_angle;
}

/* A course sector's origin. */

static void course_sector_origin(int sector, int *origin)
{
    struct NodeOrigin { int xyz[3]; };

    *(struct NodeOrigin *)origin = *(struct NodeOrigin *)((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector]->origin;
}

/* Course sector search: the sector whose center is nearest pos, refined by update_course_sector. */

int find_course_sector(int *pos)
{
    struct TrackNode *node;
    int best, min, i, dx, dy, dz, d, count;

    best = -1;
    min = 0x7fffffff;
    count = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->count;
    for (i = 0; i < count; i++) {
        node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[i];
        dx = (node->center[0] - pos[0]) >> 16;
        dy = (node->center[1] - pos[1]) >> 16;
        dz = (node->center[2] - pos[2]) >> 16;
        d = dx * dx + dy * dy + dz * dz;
        if (d < min) {
            min = d;
            best = i;
        }
    }
    if (best == -1)
        return best;
    return update_course_sector(best, pos);
}

/* Course sector tracking: from a sector, step back or forward to the one whose span holds pos. */

int update_course_sector(int sector, int *pos)
{
    struct TrackNode *node, *next;
    int delta[3];
    int next_sector;

    next = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    for (;;) {
        node = next;
        delta[0] = pos[0] - node->origin[0];
        delta[1] = pos[1] - node->origin[1];
        delta[2] = pos[2] - node->origin[2];
        if (dot_long_short(delta, node->normal) >= 0)
            break;
        next = node->prev;
        if (!next)
            return sector;
        sector = node->prev_index;
    }
    for (;;) {
        next = node->next;
        if (!next)
            return sector;
        next_sector = node->next_index;
        node = next;
        delta[0] = pos[0] - node->origin[0];
        delta[1] = pos[1] - node->origin[1];
        delta[2] = pos[2] - node->origin[2];
        if (dot_long_short(delta, node->normal) < 0)
            return sector;
        sector = next_sector;
    }
}

/* A course sector's plane normal, as x, z and y. */

static void course_sector_normal(int sector, int *x, int *z, int *y)
{
    struct TrackNode *node;

    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    *x = node->normal[0];
    *z = node->normal[2];
    *y = node->normal[1];
}

/* hit_t: crossing point along from..to in 1/4096; 4096 is no crossing */
struct WallProbe {
    int from[3];
    int to[3];
    int hit_t;
    char hit_result_tail[0x2c - 0x1c];
};

struct WallIntersectProbe;
struct WallIntersectCourseMap;
void intersect_course_walls(struct WallIntersectProbe *quads, struct WallIntersectCourseMap *map);

void probe_track_walls(int index, struct WallProbe *probes)
{
    struct TrackNode *node;

    probes[0].hit_t = 4096;
    probes[1].hit_t = 4096;
    probes[2].hit_t = 4096;
    probes[3].hit_t = 4096;
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[index];
    intersect_course_walls((struct WallIntersectProbe *)probes, (struct WallIntersectCourseMap *)node);
    intersect_course_walls((struct WallIntersectProbe *)probes, (struct WallIntersectCourseMap *)node->next);
    intersect_course_walls((struct WallIntersectProbe *)probes, (struct WallIntersectCourseMap *)node->prev);
}

/* Distance along the lap of pos: its sector's distance plus the fraction of the way to the next. */

int course_distance(int sector, int *pos)
{
    int relative[3];
    struct TrackNode *node, *next;
    int from, to, total, fraction;
    int distance, length, result;

    sector = update_course_sector(sector, pos);
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    next = node->next;
    relative[0] = pos[0] - node->origin[0];
    relative[1] = pos[1] - node->origin[1];
    relative[2] = pos[2] - node->origin[2];
    from = dot_long_short(relative, node->normal);
    from = ((long long)from * node->scale_here) >> 12;
    relative[0] = next->origin[0] - pos[0];
    relative[1] = next->origin[1] - pos[1];
    relative[2] = next->origin[2] - pos[2];
    to = dot_long_short(relative, next->normal);
    to = ((long long)to * node->scale_next) >> 12;
    total = to + from;
    if (total != 0)
        fraction = ((long long)from * 4096) / total;
    else
        fraction = 0;
    distance = node->distance;
    length = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->length;
    result = next->distance - distance;
    if (result > length)
        result -= length;
    else if (result < 0)
        result += length;
    result = ((long long)result * fraction) >> 12;
    result += distance;
    if (result > length)
        result -= length;
    else if (result < 0)
        result += length;
    return result;
}

typedef struct WallIntersectProbe {
    int x0;
    int z0;
    int after_start_padding;
    int x1;
    int z1;
    int after_end_padding;
    int dist;
    short hit_x;
    short hit_z;
    short lx0;
    short lz0;
    short lz1;
    short lx1;
    short neg_dz;
    short dx;
} WallIntersectProbe;

typedef struct {
    unsigned int verts;
    unsigned int dir;
} CourseWallEdge;

typedef struct {
    int count;
    CourseWallEdge edges[1];
} CourseWallEdgeList;

typedef struct {
    unsigned int xz;
    int pad;
} CourseWallVertex;

typedef struct WallIntersectCourseMap {
    char lead_padding[0x30];
    int x;
    int y;
    int z;
    char pad3c[0x98 - 0x3c];
    CourseWallEdgeList *walls;
    char pad9c[0xa4 - 0x9c];
    CourseWallVertex *verts;
} WallIntersectCourseMap;

void intersect_course_walls(WallIntersectProbe *quads, WallIntersectCourseMap *map)
{
    CourseWallEdgeList *wl;
    int count;
    CourseWallEdge *edge;
    WallIntersectProbe *p;
    int n;
    int bx, bz;
    int x0, z0, x1, z1;
    int dx, dz;
    int zero;
    WallIntersectProbe *cur, *next;
    CourseWallVertex *verts;
    unsigned int m0, m1;
    int inner;

    wl = map->walls;
    count = wl->count;
    if (count == 0) {
        return;
    }
    edge = wl->edges;
    bx = map->x & ~0xfffff;
    bz = map->z & ~0xfffff;
    p = quads;
    n = 4;
    do {
        x0 = p->x0;
        z0 = p->z0;
        x1 = p->x1;
        z1 = p->z1;
        x0 = (x0 - bx) >> 8;
        z0 = (z0 - bz) >> 8;
        x1 = (x1 - bx) >> 8;
        z1 = (z1 - bz) >> 8;
        dx = x1 - x0;
        dz = z1 - z0;
        p->lx0 = x0;
        p->lz0 = z0;
        p->lz1 = z1;
        p->lx1 = x1;
        if (x0 < -32767 || x0 > 32767 ||
            x1 < -32767 || x1 > 32767 ||
            z0 < -32767 || z0 > 32767 ||
            z1 < -32767 || z1 > 32767) {
            dz = 0;
            dx = 0;
        }
        n--;
        p->neg_dz = -dz;
        p->dx = dx;
        p++;
    } while (n != 0);

    zero = 0;
    __asm__ volatile (
        ".set push\n\t"
        ".set noreorder\n\t"
        "mtc2 %0, $1\n\t"
        "mtc2 %0, $3\n\t"
        "ctc2 %0, $4\n\t"
        "ctc2 %0, $12\n\t"
        ".set pop"
        : : "r"(zero)
    );

    cur = quads;
    verts = map->verts;
    m0 = *(unsigned int *)&cur->lx0;
    m1 = *(unsigned int *)&cur->lz1;
    while (count != 0) {
        unsigned int w = edge->verts;
        unsigned int vert1;
        int mac1, mac2, mac3;
        count--;
        mac2 = verts[w & 0xffff].xz;
        vert1 = verts[w >> 16].xz;
        __asm__ volatile ("lwc2 $0, %0" : : "m"(edge->dir));
        __asm__ volatile ("ctc2 %0, $3" : : "r"(mac2));
        __asm__ volatile ("ctc2 %0, $8" : : "r"(mac2));
        __asm__ volatile ("ctc2 %0, $11" : : "r"(vert1));
        inner = 4;
        do {
            __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
            __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
            __asm__ volatile ("ctc2 %0, $2" : : "r"(m1));
            /* Retail emits trapping addi (plain inner-- emits addiu). */
            __asm__ volatile ("addi %0, %0, -1" : "=r"(inner) : "0"(inner));
            __asm__ volatile (
                ".set push\n\t"
                ".set noreorder\n\t"
                "nop\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x406012\n\t"
                ".set pop"
            );
            __asm__ volatile ("ctc2 %0, $9" : : "r"(m1));
            __asm__ volatile ("ctc2 %0, $10" : : "r"(m1));
            __asm__ volatile ("lwc2 $2, %0" : : "m"(*(unsigned int *)&cur->neg_dz));
            next = quads;
            if (inner != 0) {
                next = cur + 1;
            }
            m0 = *(unsigned int *)&next->lx0;
            m1 = *(unsigned int *)&next->lz1;
            __asm__ volatile ("mfc2 %0, $27" : "=r"(mac3));
            __asm__ volatile ("mfc2 %0, $25" : "=r"(mac1));
            __asm__ volatile ("mfc2 %0, $26" : "=r"(mac2));
            /* Retail emits trapping sub (plain -= emits subu). */
            __asm__ volatile ("sub %0, %0, %1" : "=r"(mac1) : "r"(mac3), "0"(mac1));
            __asm__ volatile ("sub %0, %0, %1" : "=r"(mac2) : "r"(mac3), "0"(mac2));
            __asm__ volatile (
                ".set push\n\t"
                ".set noreorder\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x42e012\n\t"
                ".set pop"
            );
            {
                int cond = mac1 ^ mac2;
                int denom = mac1 - mac2;
                if (cond < 0) {
                    int d2, d3;
                    __asm__ volatile ("mfc2 %0, $26" : "=r"(d2));
                    __asm__ volatile ("mfc2 %0, $25" : "=r"(mac3));
                    __asm__ volatile ("mfc2 %0, $27" : "=r"(d3));
                    mac3 -= d2;
                    d3 -= d2;
                    if ((mac3 ^ d3) < 0) {
                        int best = cur->dist;
                        int t = ((long long)mac1 * 4096) / denom;
                        if (t < best) {
                            int hx, hz;
                            cur->dist = t;
                            __asm__ volatile ("swc2 $0, %0" : "=m"(*(unsigned int *)&cur->hit_x));
                            hx = cur->hit_x;
                            hz = cur->hit_z;
                            cur->hit_x = hz;
                            cur->hit_z = -hx;
                        }
                    }
                }
            }
            cur = next;
        } while (inner != 0);
        edge++;
    }
}

struct CameraEventList {
    unsigned short count;
    unsigned short mod;
    CameraEvent *items[1];
};
extern int *g_gtmain_track_nodes_ptr;

CameraEvent *camera_event_find(int lap, int course_dist)
{
    struct CameraEventList *list = g_gtmain_course_data_ptr->camera_events;
    int total = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->length;
    int mod = list->mod;
    int count = list->count;
    int i;
    if (mod != 0 && lap > mod) {
        lap = ((lap - 1) % mod) + 1;
    }
    for (i = 0; i < count; i++) {
        CameraEvent *e = list->items[i];
        int lmin = e->lap_min;
        int lmax = e->lap_max;
        if (lap >= lmin && lap <= lmax) {
            int start = e->start;
            int end = e->end;
            int pos = course_dist;
            if (end < start) {
                end += total;
            }
            if (lap > lmin) {
                pos += total;
            }
            if (pos >= start && pos < end) {
                return e;
            }
        }
    }
    return 0;
}

typedef struct {
    char lead_padding[0x110];
    char *lists[33];
    char data[1];
} CourseHeaderLists;

void *course_fixup_header_lists(char *hdr_raw)
{
    CourseHeaderLists *hdr = (CourseHeaderLists *)hdr_raw;
    char *p = hdr->data;
    int i;
    for (i = 0; i < 33; i++) {
        hdr->lists[i] = p;
        p += (*(int *)p * 28 + 4);
    }
    return p;
}

typedef struct {
    char *first;
    char *lists[8];
    char *tailA;
    char *tailB;
    int firstCount;
    unsigned short counts[8];
    unsigned short tailACount;
    unsigned short tailBCount;
} ListLayout;

unsigned char k_gtmain_course_prim_list_strides[8] = { 12, 12, 20, 24, 12, 12, 20, 24 };

char *course_fixup_block_mesh(char *p)
{
    ListLayout *layout = (ListLayout *)p;
    int i;
    char *end;

    p += sizeof(*layout);
    layout->first = p;
    end = (char *)(layout->firstCount * 8 + (unsigned long)p);
    p = end;
    for (i = 0; i < 8; i++) {
        layout->lists[i] = p;
        p += layout->counts[i] * k_gtmain_course_prim_list_strides[i];
    }
    layout->tailA = p;
    end = (char *)(layout->tailACount * 16 + (unsigned long)p);
    p = end;
    layout->tailB = p;
    return (char *)(layout->tailBCount * 20 + (unsigned long)p);
}

void *course_skip_wall_edges(int *edges)
{
    return (char *)edges + ((*edges << 3) + 4);
}

typedef struct {
    int pad[2];
    unsigned short counts[16];
    unsigned int *lists[16];
    unsigned int entries[1];
} ListBlock;

typedef struct {
    int pad[42];
    int offsets[8];
} ListOffsets;


unsigned int *course_fixup_surface_grid(ListBlock *block, ListOffsets *offsets)
{
    unsigned int *entry = block->entries;
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        block->lists[i] = entry;
        for (j = 0; j < block->counts[i]; j++) {
            unsigned int word = *entry;
            int type = (word >> 16) & 7;
            *entry++ = k_gtmain_course_prim_list_strides[type] * (word & 0xffff) + offsets->offsets[type];
        }
    }
    return entry;
}

void *course_skip_vis_list(unsigned short *list)
{
    return (char *)list + (((*list | 1) << 1) + 2);
}

typedef struct Node {
    unsigned short a;
    unsigned short b;
    struct Node *pa;
    struct Node *pb;
    char pad[136];
    char *p148;
    char *p152;
    char *p156;
    char *p160;
} Node;

typedef struct {
    int pad;
    unsigned short count;
    unsigned short tex_entry_count;
    char *tail;
    Node *nodes[1];
} Model;


int course_fixup_blocks(Model *m)
{
    int i;
    int n = m->count;
    char *p = (char *)&m->nodes[n];
    Node *node;
    char *end;
    int k;

    for (i = 0; i < n; i++) {
        m->nodes[i] = (Node *)p;
        node = (Node *)p;
        p = course_fixup_block_mesh(p + sizeof(Node));
        node->p148 = p;
        p = course_fixup_block_mesh(p);
        node->p152 = p;
        p = course_skip_wall_edges((int *)p);
        node->p156 = p;
        p = (char *)course_fixup_surface_grid(p, node);
        node->p160 = p;
        p = course_skip_vis_list((unsigned short *)p);
    }
    m->tail = p;
    end = (char *)(m->tex_entry_count * 32 + (unsigned long)p);
    p = end;
    k = *(int *)p;
    p += 4;
    p += k * 16;
    n = m->count;
    for (i = 0; i < n; i++) {
        node = m->nodes[i];
        k = node->a;
        if (k != -1)
            node->pa = m->nodes[k];
        else
            node->pa = 0;
        k = node->b;
        if (k != -1)
            node->pb = m->nodes[k];
        else
            node->pb = 0;
    }
    return (int)p;
}

typedef struct {
    unsigned int count;
    void *ptrs[1];
} CoursePtrTable;

void *course_fixup_models(unsigned int *tbl_raw)
{
    CoursePtrTable *tbl = (CoursePtrTable *)tbl_raw;
    unsigned int n = tbl->count;
    unsigned int i;
    char *p = (char *)&tbl->ptrs[n];
    for (i = 0; i < n; i++) {
        tbl->ptrs[i] = p;
        p += (*(unsigned short *)p << 3) + 4;
    }
    return p;
}

struct CourseModelLodEntry {
    int pad;
    int idx;
};
struct CourseModelLodTable {
    unsigned short count;
    unsigned short pad;
    struct CourseModelLodEntry items[1];
};
struct CourseModelLodList {
    unsigned int count;
    struct CourseModelLodTable *ptrs[1];
};
struct RefList {
    int pad;
    int ptrs[1];
};
void course_bind_model_meshes(struct CourseModelLodList *lods, struct RefList *meshes)
{
    unsigned int n = lods->count;
    unsigned int i;
    for (i = 0; i < n; i++) {
        struct CourseModelLodTable *obj = lods->ptrs[i];
        unsigned int m;
        unsigned int j;
        model_lod_square_dists((struct LodTable *)obj);
        m = obj->count;
        for (j = 0; j < m; j++) {
            int idx = obj->items[j].idx;
            if (idx != -1) {
                obj->items[j].idx = meshes->ptrs[idx];
            }
        }
    }
}

void *course_mesh_pool_relocate(void *q);

void *course_fixup_meshes(unsigned int *tbl_raw)
{
    CoursePtrTable *tbl = (CoursePtrTable *)tbl_raw;
    char buf[1024];
    unsigned int n = tbl->count;
    unsigned int i;
    void *p = (void *)&tbl->ptrs[n];
    for (i = 0; i < n; i++) {
        tbl->ptrs[i] = p;
        p = course_mesh_pool_relocate(p);
        p = course_data_skip_entries((int *)p, buf);
    }
    return p;
}

void *course_skip_camera_path(unsigned short *path)
{
    switch (path[0]) {
    case 0:
        return (char *)path + ((path[1] << 4) + 4);
    case 1:
        return (char *)path + (path[1] * 56 + 4);
    default:
        return 0;
    }
}

struct CourseCameraEventTable {
    unsigned short count;
    unsigned short pad;
    unsigned char *ptrs[1];
};
unsigned char *course_fixup_camera_events(struct CourseCameraEventTable *tbl)
{
    int n = tbl->count;
    unsigned char *p = (unsigned char *)&tbl->ptrs[n];
    int i;
    for (i = 0; i < n; i++) {
        tbl->ptrs[i] = p;
        switch (*(unsigned short *)p) {
        case CAMERA_EVENT_PATH:
            p = course_skip_camera_path(p + 24);
            break;
        case CAMERA_EVENT_FIXED:
            p += 40;
            break;
        case CAMERA_EVENT_PRESET:
            p += 20;
            break;
        case CAMERA_EVENT_ZOOM:
            p = course_skip_camera_path(p + 28);
            break;
        }
    }
    return p;
}

/* Header of the loaded course.file data; course_set_pointers fills in its section pointers. */


void course_set_pointers(CourseData *data)
{
    int models;
    void *meshes;
    void *camera_events;

    g_gtmain_course_data_ptr = data;
    data->nodes = course_fixup_header_lists(data);
    g_gtmain_track_nodes_ptr = (int)data->nodes;
    models = course_fixup_blocks(data->nodes);
    data->models = (struct ModelTable *)models;
    meshes = course_fixup_models(models);
    camera_events = course_fixup_meshes(meshes);
    data->camera_events = camera_events;
    course_bind_model_meshes(models, meshes);
    g_gtmain_course_ai_lines_ptr = (int)course_fixup_camera_events(camera_events);
}
