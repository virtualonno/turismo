/* The sprintf cursor immediately follows the last three words of the
   constructor guard's 16-byte BSS slot. */
static int s_guard_padding[3];
char *g_gtmain_sprintf_cursor;
