/* Default records: names the two top entries of a record table "G.T.GOLD" and "G.T.SILVER". */
#include "records.h"
#include "gt_crt.h"
#include "gold_silver_entries.h"

static const char s_silver[] = "G.T.SILVER";
static const char s_gold[] = "G.T.GOLD";
static char *k_boot_default_rank_names[2] = { (char *)s_gold, (char *)s_silver };

void init_gold_silver_entries(RecordEntry *entries, int *times)
{
    int i;

    for (i = 0; i < 2; i++) {
        crt_strcpy(entries[i].name, k_boot_default_rank_names[i]);
        entries[i].time = times[i];
    }
}

/* Primary and secondary 32 KiB GPU primitive buffers (COMMON hash order: buf_0 < buf_1). */
char g_boot_prim_buf_0[0x8000];
char g_boot_prim_buf_1[0x8000];
