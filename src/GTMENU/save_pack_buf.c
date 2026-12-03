/* Pack save payload, increment stored car IDs, and write trailing checksum.
 * Taikenban GTMENU.EXE (0x800117e0) logs this as "SAVE-SECURE:MEMORY=0x%lX\n". */
#include "garage_save.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_save_payload[];

void save_pack_buffer(GarageSave *save)
{
    int i;

    crt_memcpy(save, g_gtmenu_save_payload, sizeof(*save));
    for (i = 0; i < save->count; i++) {
        save->cars[i].code++;
    }
    save->checksum = compute_state_checksum((unsigned char *)save, sizeof(*save) - sizeof(save->checksum));
}
