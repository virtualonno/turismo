/* Common storage block 1: state hand-off and ordering table buffers. */
#include "system/gtos_state.h"
#include "ending/ending_decls.h"

GtosSpuStateBuf g_gtend_gtos_state;
char g_gtend_ot_buffer[0x100];
