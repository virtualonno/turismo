#ifdef VERSION_EU
extern int g_gtos_sysdat_bgm_count;
extern int g_gtos_eu_sysdat_bgm_titles;
int pstr_skip();

int music_track_count(void)
{
    int count;

    count = *(short *)&g_gtos_sysdat_bgm_count;
    return count;
}

int music_track_title_eu(int track_index)
{
    return pstr_skip(g_gtos_eu_sysdat_bgm_titles, track_index) + 1;
}
#endif
