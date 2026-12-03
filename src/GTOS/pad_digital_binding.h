#ifndef PAD_DIGITAL_BINDING_H
#define PAD_DIGITAL_BINDING_H

struct PadActionMap;
void pad_replace_digital_binding(int old_btn, int new_btn, struct PadActionMap *map);

#endif
