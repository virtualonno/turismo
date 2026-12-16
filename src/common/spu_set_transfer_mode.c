/* Sets the SPU transfer mode and updates both SDK transfer-mode globals. */
#include "spu_set_transfer_mode.h"
extern long _spu_transMode;
extern long _spu_trans_mode;

void spu_set_transfer_mode(int mode)
{
    int trans_mode;

    if ((unsigned int)mode >= 2) {
        trans_mode = 0;
    } else {
        trans_mode = mode;
    }
    /* Repeating the range guard keeps the sltu predicate live across basic
     * blocks so trans_mode stays in $2 and the comparison in $3 without a
     * register pin. */
    if ((unsigned int)mode >= 2) {
        trans_mode = 0;
    }
    _spu_trans_mode = mode;
    _spu_transMode = trans_mode;
}
