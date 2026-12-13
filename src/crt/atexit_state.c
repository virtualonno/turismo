/* The ending program supplies its own stack reserve in main.c. */
#ifndef PROGRAM_GTEND
unsigned int g_crt_heap_buf = 0x10000;
#endif
int g_gtmain_crt_atexit_initialized = 0;
