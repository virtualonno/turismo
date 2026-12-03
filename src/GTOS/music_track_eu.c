#ifdef VERSION_EU
extern short g_gtos_sysdat_bgm_count;
extern int g_gtos_eu_sysdat_bgm_titles;
char *pstr_skip(char *p, int count);

int music_track_count(void)
{
    int count;

    count = g_gtos_sysdat_bgm_count;
    return count;
}

int music_track_title_eu(int track_index)
{
    return (int)(pstr_skip((char *)g_gtos_eu_sysdat_bgm_titles, track_index) + 1);
}
#endif
