#ifndef GT_OFFSETOF_H
#define GT_OFFSETOF_H

#define offsetof(type, member) ((unsigned long)&((type *)0)->member)

#endif
