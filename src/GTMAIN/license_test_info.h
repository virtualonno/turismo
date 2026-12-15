#ifndef GTMAIN_LICENSE_TEST_INFO_H
#define GTMAIN_LICENSE_TEST_INFO_H
#include "gt_config.h"

struct LicenseTestInfo {
    int mode;
    int time_limit;
    const char *car;
    const char *course;
#if GT_LOCALE_WEST
    int test_index;
#else
    const char **description;
#endif
    int transmission_briefing;
};

struct LicenseTestInfo *current_license_test(void);

#endif
