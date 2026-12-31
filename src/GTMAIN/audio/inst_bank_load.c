#include "cd/cd_decls.h"
#include "audio/gt_sound.h"
#include "audio/inst_bank.h"
#include "gt_crt.h"
#include "../gtmain_internal.h"

void gtmain_load_inst_bank(struct InstBank *bank, unsigned int spu_addr, int buf, int buf_size, int index)
{
    int path;
    ArchiveHeader *header;
    struct InstBank *loaded;
    int header_buf[512];
    int lba;

    path = sound_archive_path();
    header = (ArchiveHeader *)archive_read_header((char *)path, &lba, header_buf, 0x800);
    loaded = (struct InstBank *)archive_read_entry((char *)path, header, lba, index, (unsigned char *)buf, 0);
    crt_memcpy(bank, loaded, loaded->spu_data);
    inst_bank_relocate(loaded, spu_addr);
    inst_bank_relocate(bank, spu_addr);
    spu_dma_upload(bank->spu_base, (unsigned char *)loaded->spu_data, loaded->spu_data_size);
}

int sound_archive_path(void)
{
    return crt_getenv((int)"sound");
}
