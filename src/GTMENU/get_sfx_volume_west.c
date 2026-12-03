#ifdef VERSION_WEST
extern int se_volume;

int get_sfx_volume(void)
{
    return *(unsigned short *)&se_volume;
}
#endif
