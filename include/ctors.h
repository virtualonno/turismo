#ifndef CTORS_H
#define CTORS_H

extern void (*__CTOR_LIST__[2])(void);
extern void __do_global_ctors(void);

#endif
