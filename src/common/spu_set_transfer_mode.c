/* Sets the SPU transfer mode and updates both SDK transfer-mode globals. */
extern int _spu_transMode;
extern int _spu_trans_mode;

void spu_set_transfer_mode(int mode)
{
    int trans_mode;

    if ((unsigned int)mode >= 2) {
        trans_mode = 0;
    } else {
        trans_mode = mode;
    }
    /* Repeating the range guard keeps the sltu predicate live across basic
     * blocks until jump2 folds it, letting GCC 2.7.2 global-alloc assign
     * trans_mode to $2 and the comparison to $3 without a register pin. */
    if ((unsigned int)mode >= 2) {
        trans_mode = 0;
    }
    _spu_trans_mode = mode;
    _spu_transMode = trans_mode;
}
