/* Makes the current course its two-player variant ("2p_" + its name) when one exists. */
#include "gt_crt.h"
#include "../gtmain_internal.h"

void select_2p_course(void)
{
    char name[32];
    char *prefix = crt_strcpy(name, "2p_");
    char *course = course_code_by_index(current_course);
    int idx = find_course_by_name(crt_strcat(prefix, course));
    if (idx >= 0) {
        current_course = idx;
    }
}
