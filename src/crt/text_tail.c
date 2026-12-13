/* Pads the CRT text member to a 16-byte boundary via an empty inline literal. */
static inline const char *crt_text_tail(void)
{
    return "";
}
