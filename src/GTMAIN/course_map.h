#ifndef GTMAIN_COURSE_MAP_H
#define GTMAIN_COURSE_MAP_H

typedef struct {
    int xz;
    short y;
} CourseVert;

typedef struct {
    short x0;
    short z0;
    short shx;
    short shz;
    unsigned short count[16];
    unsigned int **list[16];
} CourseGrid;

typedef struct {
    char pad_0[0x30];
    int x;
    int y;
    int z;
    char pad_1[0x9c - 0x3c];
    CourseGrid *grid;
    unsigned char pad_2[4];
    CourseVert *verts;
} CourseMap;

unsigned int *find_surface_polygon(CourseMap *map, int *pos);
int interpolate_surface_height(CourseMap *map, int *poly, int *pos);

#endif
