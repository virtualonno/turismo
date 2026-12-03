/* Ending completion flag and full-screen (640x480) ClearImage rectangle. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtend_internal.h"

int g_gtend_ending_done = 0;

RECT k_gtend_clear_screen_rect = { 0, 0, 640, 480 };
