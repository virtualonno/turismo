/* C runtime startup: records linker section extents, clears .bss, runs
   crt_runtime_init, and passes main's return status to crt_exit. */
#include "gt_config.h"
#include "gt_crt.h"
#include "system/system_decls.h"
#include "system/heap.h"

/* The linker supplies the bounds of .text, .data and .bss. */
extern char _ftext[], etext[], _fdata[], edata[];
extern char _fbss[];

static char *programTextStart = _ftext;
static int programTextSize = 0;
static char *programDataStart = _fdata;
static int programDataSize = 0;
static char *programBssStart = _fbss;
static int programBssSize = 0;

extern int main(int, char **);

#if GT_LOCALE_WEST
int g_crt_main_argc = 0;
char **g_crt_main_argv = 0;
#else
int g_crt_main_argc;
char **g_crt_main_argv;
#endif

void _crt_start(int argc, char **argv)
{
    long *p;

    programTextSize = etext - _ftext;
    programDataSize = edata - _fdata;
    programBssSize = end - _fbss;
    g_crt_main_argc = argc;
    g_crt_main_argv = argv;
    p = (long *)end;
    while (p >= (long *)_fbss) {
        *--p = 0;
    }
    crt_runtime_init();
    crt_exit(main(argc, argv));
}
