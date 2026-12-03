/* Name entry: draws the on-screen keyboard for the player's name. */
#ifdef VERSION_WEST
#ifdef VERSION_EU
#define NAME_ENTRY_KBD g_gtmain_eu_name_entry_kbd
#else
#define NAME_ENTRY_KBD g_gtmain_us_name_entry_kbd
#endif
extern char NAME_ENTRY_KBD[16] ;
void keyboard_draw();
int name_entry_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (int)NAME_ENTRY_KBD, x + 0x20, y + 0x38, shade);
    return 0;
}
#endif
