/* Text replacement in the on-screen keyboard. */
#include "keyboard_input.h"
#include "gt_crt.h"


int keyboard_set_text(KbState *kb, const char *str)
{
    int len;

    crt_strcpy(kb->str, str);
    len = crt_strlen(str);
    kb->len = len;
    kb->pos = len;
    return len;
}
