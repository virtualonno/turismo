struct GtmenuPlayerSaveState {
    char pad[27624];
    int flags;
};
extern struct GtmenuPlayerSaveState g_gtmenu_gtos_player_state;
void gtmenu_cleanup();
void gtosExit(void *state);
void gtmenu_hw_shutdown();
void handoff_state_and_reboot(char *state);

static void gtmenu_exit_save_state(void)
{
    gtmenu_cleanup();
    g_gtmenu_gtos_player_state.flags |= 0x10c40037;
    gtosExit(&g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    handoff_state_and_reboot((char *)&g_gtmenu_gtos_player_state);
}
