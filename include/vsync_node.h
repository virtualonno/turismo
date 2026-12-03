#ifndef VSYNC_NODE_H
#define VSYNC_NODE_H

/* A routine called every vertical blank, kept in a list ordered by ascending prio. */
typedef struct VSyncNode {
    struct VSyncNode *prev;
    struct VSyncNode *next;
    void (*fn)(void);
    unsigned int prio;
} VSyncNode;

#endif
