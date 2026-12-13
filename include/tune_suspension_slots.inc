struct PartSlotPair g_tune_slots_0[6] = {
    { (char *)k_gt_tune_lbl_tires, g_tune_empty },
    { (char *)k_gt_tune_lbl_brake_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_brake_controller, g_tune_empty },
    { (char *)k_gt_tune_lbl_suspension_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_front_stabilizer, g_tune_empty },
    { (char *)k_gt_tune_lbl_rear_stabilizer, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_suspension_links[6] = {
    { 3, (struct PartLabel *)&g_tune_slots_0[0] },
    { 3, (struct PartLabel *)&g_tune_slots_0[1] },
    { 3, (struct PartLabel *)&g_tune_slots_0[2] },
    { 3, (struct PartLabel *)&g_tune_slots_0[3] },
    { 3, (struct PartLabel *)&g_tune_slots_0[4] },
    { 3, (struct PartLabel *)&g_tune_slots_0[5] },
};
