/* Complete the 16-byte guard slot after s_initialized. Separate words
   keep the assembler from doubleword-aligning a 12-byte local common. */
static int s_guard_word1, s_guard_word2, s_guard_word3;
