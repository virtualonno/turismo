#ifdef VERSION_WEST
extern int se_volume;

void set_sfx_volume(int volume)
{
    *(short *)&se_volume = volume;
}
#endif
