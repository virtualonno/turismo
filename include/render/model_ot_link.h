#ifndef MODEL_OT_LINK_H
#define MODEL_OT_LINK_H

static inline void link_prim_ot(unsigned int *ot, void *p)
{
    unsigned int ot_next;
    unsigned int sh = (unsigned int)((unsigned long)p << 8);
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(sh, ot, 2);
    SWL_OFF(ot_next, p, 2);
}

#endif
