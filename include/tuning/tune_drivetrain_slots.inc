struct PartSlotPair g_tune_slots_2[4] = {
    { (char *)k_gt_tune_lbl_gear_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_flywheel, g_tune_empty },
    { (char *)k_gt_tune_lbl_clutch, g_tune_empty },
    { (char *)k_gt_tune_lbl_drive_shaft, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_drivetrain_links[4] = {
    { 3, (struct PartLabel *)&g_tune_slots_2[0] },
    { 3, (struct PartLabel *)&g_tune_slots_2[1] },
    { 3, (struct PartLabel *)&g_tune_slots_2[2] },
    { 3, (struct PartLabel *)&g_tune_slots_2[3] },
};
