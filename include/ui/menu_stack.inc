char *MENU_STRIP_PREFIX(char *str)
{
    if (strncmp(str, "ARCADE ", 7) == 0) {
        str += 7;
    }
    return str;
}

/* Menu screen stack: puts a screen on top; -1 when all sixteen are in use. */

int menu_stack_push(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu = (struct MenuContext *)MENU_ACTIVE;

    if (menu->depth >= 15) {
        return -1;
    }
    menu->depth++;
    menu->screens[menu->depth] = screen;
    return 0;
}

/* Menu screen stack: returns to the previous screen; -1 when only the first is left. */

int MENU_POP(void)
{
    struct MenuContext *menu = (struct MenuContext *)MENU_ACTIVE;
    int ret;

    if (menu->depth > 0) {
        menu->depth--;
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}

/* Menu screen stack: puts a screen in place of the top one. */

#ifdef MENU_REPLACE_STATIC
static
#endif
void MENU_REPLACE(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu = (struct MenuContext *)MENU_ACTIVE;

    menu->screens[menu->depth] = screen;
}

/* Select the footer transition used by the running menu. */

void menu_set_fade_speed(int mode)
{
    ((struct MenuContext *)MENU_ACTIVE)->footer_mode = mode;
}
