#ifndef NEGCON_CALIB_UPDATE_H
#define NEGCON_CALIB_UPDATE_H

#include "player_pad.h"

struct PadConfig;
extern int negcon_calib_update(int sel, PadState *primary_input, PadState *secondary_input, int slot, struct PadConfig *profile);

#endif
