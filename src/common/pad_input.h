#ifndef COMMON_PAD_INPUT_H
#define COMMON_PAD_INPUT_H

#include "pad_mgr.h"

#ifdef PROGRAM_GTOS
#define PAD_DMA_BUFFERS g_gtos_pad_dma_bufs
#define PAD_MANAGER g_gtos_pad_mgr_state
#else
#define PAD_DMA_BUFFERS g_gtmain_pad_dma_buf
#define PAD_MANAGER g_gtmain_pad_driver_state
#endif

#endif
