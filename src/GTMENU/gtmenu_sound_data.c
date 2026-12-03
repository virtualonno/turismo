/* GTMENU sound driver initialized state (48 B, identical JP/US/EU). */

/* Sound module globals keep their original 16-byte IDO .data alignment slots. */
int g_gtmenu_spu_driver_ready = 0;
static int s_gtmenu_spu_driver_ready_pad[3] = { 0, 0, 0 };

int g_gtmenu_spu_tick_counter = 0;
static int s_gtmenu_spu_tick_counter_pad[3] = { 0, 0, 0 };

int g_gtmenu_seq_driver_ready = 0;
static int s_gtmenu_seq_driver_ready_pad[3] = { 0, 0, 0 };
