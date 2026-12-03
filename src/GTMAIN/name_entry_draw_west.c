/* Name entry: draws the on-screen keyboard for the player's name. */
#ifdef VERSION_WEST
#ifdef VERSION_EU
#define NAME_ENTRY_KBD name_entry_keyboard
#else
#define NAME_ENTRY_KBD name_entry_keyboard
#endif
struct KbState;
extern struct KbState NAME_ENTRY_KBD;
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);
int name_entry_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, &NAME_ENTRY_KBD, x + 0x20, y + 0x38, shade);
    return 0;
}
#endif
