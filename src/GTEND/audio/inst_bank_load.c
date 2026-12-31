#include "cd/cd_decls.h"
#include "../inst_bank_load.h"
#include "gt_crt.h"
#include "../gtend_internal.h"
#include "../sound_entry.h"

/* Load an instrument bank from disc into main RAM and SPU RAM. */


void gtend_load_inst_bank(struct InstBank *bank, unsigned int spu_addr, void *buf, int header_size, int index)
{
    char *path;
    void *header;
    struct InstBank *src;
    int header_buf[512];
    int lba;

    path = (char *)get_sound_archive_path();
    header = archive_read_header(path, &lba, header_buf, sizeof(header_buf));
    src = archive_read_entry(path, header, lba, index, buf, 0);
    crt_memcpy(bank, src, src->spu_data);
    inst_bank_relocate(src, spu_addr);
    inst_bank_relocate(bank, spu_addr);
    spu_dma_upload(bank->spu_base, (unsigned char *)src->spu_data, src->spu_data_size);
}

/* Plays a sound effect centred, or a stereo pair of entries hard left and
   hard right. */

void sound_entry_play_stereo(SoundEntry *entry, int stereo)
{
    if (stereo == 0) {
        sound_entry_play(entry, 0x4000, 0x40, 0);
    } else {
        sound_entry_play(entry, 0x4000, 0, 0);
        sound_entry_play(entry + 1, 0x4000, 0x7f, 0);
    }
}
