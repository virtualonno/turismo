#ifdef VERSION_WEST
#ifdef VERSION_EU
#define XA_TRACK_START_LBA g_gtmain_xa_track_start_lba_eu
#else
#define XA_TRACK_START_LBA g_gtmain_xa_track_start_lba_us
#endif
extern int XA_TRACK_START_LBA;
int xa_resume(void);
int xa_resume_if_active(void)
{
    int res;

    res = XA_TRACK_START_LBA;
    if (res != 0) {
        res = xa_resume();
    }
    return res;
}
#endif
