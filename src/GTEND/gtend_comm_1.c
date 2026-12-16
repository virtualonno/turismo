/* Common storage block 1: state hand-off and ordering table buffers. */
#include "gtos_state.h"
#include "gtend_comm_1.h"

GtosSpuStateBuf g_gtend_gtos_state;
char g_gtend_ot_buffer[0x100];
