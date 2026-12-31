/* XA streaming: whether the stream restarts (nonzero) or stops when it reaches its end. */
#include "../gtmain_internal.h"

void xa_set_repeat(int repeat)
{
    xa_repeat = repeat;
}
