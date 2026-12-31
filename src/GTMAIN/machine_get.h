#ifndef GTMAIN_MACHINE_GET_H
#define GTMAIN_MACHINE_GET_H

#include "ui/gt_screen_descriptor.h"

typedef struct {
    char frames;
    char stop_music;
    char pad_0[2];
    struct GTScreenDescriptor *next_screen;
    char flash;
    char bonus_item;
} MachineGetState;

extern MachineGetState *machine_get_state;
extern struct GTScreenDescriptor machine_get_screen;

void machine_get_setup(MachineGetState *state, int stop_music,
                       struct GTScreenDescriptor *next_screen, int screen_mode_id,
                       int bonus_item);
int machine_get_update(void);
int machine_get_draw(int x, int y, int z, int unused, int time);
int machine_get_init(void);

extern const char g_empty_machine_text[4];

#endif
