/* Retail GT writes a 32-bit word (`sw`) to Sony LIBSPU's 16-bit `_spu_tsa`
 * (followed by 2 bytes of alignment padding); kept as a 32-bit store to match. */
extern unsigned short _spu_tsa;

int spu_set_transfer_addr(int addr)
{
    *(int *)&_spu_tsa = (unsigned int)addr >> 3;
    return addr;
}
