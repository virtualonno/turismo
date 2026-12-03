#ifdef VERSION_EU
extern char g_gtos_mc_osk_edit_state[];
void keyboard_draw();

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (int)g_gtos_mc_osk_edit_state, x + 0x20, y + 0x30, shade);
}
#elif defined(VERSION_US)
extern char g_gtos_mc_osk_edit_state[];
void keyboard_draw();

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (int)g_gtos_mc_osk_edit_state, x + 0x20, y + 0x30, shade);
}
#else
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
struct KbState;
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (struct KbState *)setting_name_keyboard, x + 0x20, y + 0x30, shade);
}
#endif
