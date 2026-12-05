/*
 * Memory card initialization, start, and stop routines.
 */
#if SDK_RELEASE >= 420
#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include "card_int.h"

extern long ReadInitPadFlag(void);
extern void _copy_memcard_patch(void);
#else
/*
 * Sony NEWS-OS cc2.11 emits external symbols in first-declaration order,
 * which determines GNU ld archive extraction order for LIBCARD.A (patch.o
 * before a75.o). Declare prototypes in call order matching retail init.o.
 */
extern void InitCARD(long val);
extern long ChangeClearPAD(long val);
extern long EnterCriticalSection(void);
extern void InitCARD2(long val);
extern void _patch_card(void);
extern void _patch_card2(void);
extern void ExitCriticalSection(void);
extern long StartCARD(void);
extern long StartCARD2(void);
extern long StopCARD(void);
extern long StopCARD2(void);
extern void _ExitCard(void);
#endif

/* "Ps", a byte that differs by library, then five more; nothing reads them */
#if SDK_RELEASE >= 420
static long __ps_libinfo__[2] = {0x21037350, 0x004237ad};
#elif SDK_RELEASE >= 370
static long __ps_libinfo__[2] = {0x0c037350, 0x003799da};
#else
static long __ps_libinfo__[2] = {0x0a037350, 0x1036d31a};
#endif

void InitCARD(long val)
{
    ChangeClearPAD(0);
    EnterCriticalSection();
#if SDK_RELEASE >= 420
    if (ReadInitPadFlag() == 0) {
        val = 0;
    }
    InitCARD2(val);
    _copy_memcard_patch();
#else
    InitCARD2(val);
#endif
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

/* returns no value */
long StartCARD(void)
{
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

/* returns no value */
long StopCARD(void)
{
    StopCARD2();
#if SDK_RELEASE < 420
    _patch_card2();
#endif
    _ExitCard();
}
