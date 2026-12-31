/* Finds a name in a null-terminated list of strings. */
#include "gt_crt.h"
#include "../gtmain_internal.h"
#include "../course_indices.h"
#include <strings.h>

int string_list_index(const char **list, const char *name)
{
    int i;

    for (i = 0; list[i] != 0; ++i) {
        if (strcmp(list[i], name) == 0)
            return i;
    }
    return -1;
}

/* Course indices for the ranking tables and arcade course variants. */

int arcade_course_ranking_index(int course_idx)
{
    char *name = course_code_by_index(course_idx);
    if (strncmp(name, "arcade_", 7) == 0) {
        name += 7;
    }
    return string_list_index(k_gtmain_ranking_course_names, name);
}

int hifi_course_ranking_index(int course_idx)
{
    return string_list_index(k_gtmain_ranking_hifi_course_names, course_code_by_index(course_idx));
}

int find_arcade_course_index(int course_idx)
{
    char name[64];
    int dst = crt_strcpy(name, "arcade_");

    return find_course_by_name(crt_strcat(dst, (int)course_code_by_index(course_idx)));
}
