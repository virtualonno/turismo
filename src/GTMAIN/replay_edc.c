#include <sys/types.h>
#include <stdio.h>
#include "replay_file.h"
#include "gtmain_internal.h"

static void mc_replay_set_edc(ReplayFileHeader *header)
{
    int edc;

    printf((int)"---- replay file set edc ----\n");
    header->edc = 0;
    edc = compute_edc_checksum(header, sizeof(*header));
    header->edc = edc;
    printf((int)"    header edc<%x>\n", edc);
}

/* Note: clears header->edc before checksumming and restores it only on success;
 * on mismatch, header->edc remains 0. */
static int mc_replay_check_edc(ReplayFileHeader *header)
{
    int saved_edc;
    int status;

    printf((int)"---- replay file all load ----\n");
    saved_edc = header->edc;
    header->edc = 0;
    if (saved_edc == compute_edc_checksum(header, sizeof(*header))) {
        header->edc = saved_edc;
        printf((int)"    header edc<%x>\n", saved_edc);
        status = 0;
    } else {
        printf((int)"    header edc error.\n");
        status = -1;
    }
    return status;
}
asm("\t.globl\treplay_header_set_edc\nreplay_header_set_edc = mc_replay_set_edc\n");
asm("\t.globl\treplay_header_verify_edc\nreplay_header_verify_edc = mc_replay_check_edc\n");
