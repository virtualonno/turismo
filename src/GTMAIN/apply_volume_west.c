#ifdef VERSION_WEST
void apply_volume_noop_west(void)
{
}
#ifdef VERSION_WEST
asm("\t.globl\tapply_volume\napply_volume = apply_volume_noop_west\n");
#endif
#endif
