/* Retail GT writes a 32-bit word (`sw`) to Sony LIBSPU's 16-bit `_spu_tsa`
 * (`unsigned short _spu_tsa` at `src/lib/spu/spu.c:51`, followed by 2 bytes of
 * alignment padding before `long _spu_transMode`). Retained as a 32-bit store
 * to reproduce the retail `sw` instruction rather than a 16-bit `sh`. */
extern unsigned short _spu_tsa;

int spu_set_transfer_addr(int addr)
{
    *(int *)&_spu_tsa = (unsigned int)addr >> 3;
    return addr;
}
