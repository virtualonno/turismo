struct PartSlotPair g_tune_slots_3[2] = {
    { (char *)k_gt_tune_lbl_muffler_air_filter, g_tune_empty },
    { (char *)k_gt_tune_lbl_intercooler, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_aspiration_links[2] = {
    { 3, (struct PartLabel *)&g_tune_slots_3[0] },
    { 3, (struct PartLabel *)&g_tune_slots_3[1] },
};
