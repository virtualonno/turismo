#ifdef XA_TRACK_NAMES_CONST
const
#endif
char *XA_TRACK_NAMES_TABLE[26] = {
#if GT_LOCALE_US
    "gar", "ash", "gar", "high", "aut", "oxy", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
#elif GT_LOCALE_EU
    "gar", "ash", "swt", "coab", "sha", "tan", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
#else
    "freedom", "nobody", "green", "gt_1", "gt_2", "motc_4", "jazz", "ltw",
    "mtl_1", "gt_3", "st_se", "st2_se", "finsh2", "finsh3", "retire", "win_se",
    "fail", "ranking", "w_cha_se", "gold", "silver", "bronze", "license", "m_menu",
    "q_menu", "goodies",
#endif
};
