#include "gt_crt.h"
#include "inst_bank.h"
#include "gtos_internal.h"

/* Loads instrument bank index of the sound archive through buf, keeps its header at dst
   and uploads its samples to SPU RAM at spu_addr. */

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
struct ArchiveHeader;
void *archive_read_entry(char *, struct ArchiveHeader *, int, int, void *, unsigned int);

void gtos_inst_bank_load(struct InstBank *dst, unsigned int spu_addr, void *buf, int size, int index)
{
    char *file;
    struct ArchiveHeader *header;
    struct InstBank *bank;
    int index_buf[512];
    int lba;

    file = (char *)env_get_sound_file();
    header = archive_read_header(file, &lba, index_buf, 0x800);
    bank = archive_read_entry(file, header, lba, index, buf, 0);
    crt_memcpy(dst, bank, bank->spu_data);
    inst_bank_relocate(bank, spu_addr);
    inst_bank_relocate(dst, spu_addr);
    spu_dma_upload(dst->spu_base, bank->spu_data, bank->spu_data_size);
}

void sound_play_stereo(int sample, int is_stereo)
{
    int pitch;
    int sample_id;
    int pan;

    if (is_stereo == 0) {
        pitch = 0x4000;
        pan = 0x40;
        sample_id = sample;
    } else {
        sound_play_sample(sample, 0x4000, 0, 0);
        sample_id = sample + 0x14;
        pitch = 0x4000;
        pan = 0x7f;
    }
    sound_play_sample(sample_id, pitch, pan, 0);
}
