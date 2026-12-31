struct PartSlotPair g_tune_slots_1[3] = {
    { (char *)k_gt_tune_lbl_computer, g_tune_empty },
    { (char *)k_gt_tune_lbl_turbine_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_na_tuning, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_engine_links[3] = {
    { 3, (struct PartLabel *)&g_tune_slots_1[0] },
    { 3, (struct PartLabel *)&g_tune_slots_1[1] },
    { 3, (struct PartLabel *)&g_tune_slots_1[2] },
};
