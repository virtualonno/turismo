#include "../track_node.h"
#include "course_map.h"
#include "../gtmain_internal.h"

void query_course_surface(struct SurfaceQuery *query)
{
    struct TrackNode *first, *node;
    unsigned int *poly;
    unsigned int flags;

    unsigned short sector = update_course_sector(query->sector, query->pos);
    query->sector = sector;
    first = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    if (!(poly = find_surface_polygon((CourseMap *)node, query->pos)) &&
        !(poly = find_surface_polygon((CourseMap *)(node = node->next), query->pos)) &&
        !(poly = find_surface_polygon((CourseMap *)(node = first->prev), query->pos))) {
        query->surface.word = 0;
        query->surface.bytes[0] = 7;
        query->surface.bytes[1] = 4;
        query->height = 0x7fffffff;
    } else {
        flags = poly[1];
        query->surface.word = 0;
        query->surface.bytes[0] = flags >> 28;
        query->surface.bytes[1] = (flags >> 23) & 3;
        query->surface.bytes[2] = (flags >> 25) & 3;
        query->height = interpolate_surface_height((CourseMap *)node, (int *)poly, query->pos);
    }
}
