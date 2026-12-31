/* Pack save payload, increment stored car IDs, and write trailing checksum. */
#include "../garage_save.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"

void save_pack_buffer(GarageSave *save)
{
    int i;

    crt_memcpy(save, g_gtmenu_save_payload, sizeof(*save));
    for (i = 0; i < save->count; i++) {
        save->cars[i].code++;
    }
    save->checksum = compute_state_checksum((unsigned char *)save, sizeof(*save) - sizeof(save->checksum));
}
