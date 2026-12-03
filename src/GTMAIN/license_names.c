#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char **g_gtmain_license_title_ptrs[3];
#else
extern const char **g_gtmain_license_title_ptrs[3];
#endif

int license_test_names(void)
{
    return (int)g_gtmain_license_title_ptrs[g_gtmain_active_series_or_license_class];
}
