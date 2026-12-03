struct GtosSpuState;
extern unsigned char g_gtmenu_gtos_player_state[];
void gtmenu_cleanup(void);
void gtosExit(struct GtosSpuState *state);
void gtmenu_hw_shutdown(void);
void handoff_state_and_reboot(char *state);

static void gtmenu_exit_save_state(void)
{
    gtmenu_cleanup();
    *(int *)(g_gtmenu_gtos_player_state + 27624) |= 0x10c40037;
    gtosExit((struct GtosSpuState *)g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    handoff_state_and_reboot((char *)g_gtmenu_gtos_player_state);
}
