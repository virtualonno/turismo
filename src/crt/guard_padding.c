/* Complete the 16-byte guard slot after s_initialized. Separate words
   keep the assembler from doubleword-aligning a 12-byte local common. */
static int s_crt_guard_first_word, s_crt_guard_middle_word, s_crt_guard_last_word;
