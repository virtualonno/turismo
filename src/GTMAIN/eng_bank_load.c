#include "sound_driver.h"
#include "gt_crt.h"
#include "gtmain_internal.h"

/* ENGN engine-audio bank header (matches EngineSampleBank in engine_sound.c). */
struct EngineSampleBank {
    unsigned int magic;
    unsigned int base;
    unsigned int header_size;
    unsigned int spu_base;
    unsigned int sample_data_size;
    unsigned int sample_data_addr; /* relocated before SPU upload */
};

int archive_load_entry();

/* Loads engine sound bank `index` of the sound archive into the race primitive pool,
   copies its head to bank, relocates both to spu_addr and uploads its samples there. */
struct EngineSampleBank *load_engine_audio_bank(struct EngineSampleBank *bank, int spu_addr, int header, int base_sector, int index)
{
    int path;
    struct EngineSampleBank *loaded;

    path = sound_archive_path();
    loaded = (struct EngineSampleBank *)archive_load_entry(path, header, base_sector, index, (int)g_gtmain_race_prim_pool_0, 0);
    crt_memcpy(bank, loaded, loaded->header_size);
    engine_bank_relocate(loaded, spu_addr);
    engine_bank_relocate(bank, spu_addr);
    spu_upload_samples(bank->spu_base, (unsigned char *)loaded->sample_data_addr, loaded->sample_data_size);
    return bank;
}
