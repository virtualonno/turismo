#ifndef PART_TABLE_H
#define PART_TABLE_H

/* Car and part database: a 16-byte header, then one entry per table holding the
   table's offset; each table keeps its row count at 0x0e, its text at 0x10, its row stride
   at 0x14 and rows, numbered from 1, at 0x18. */
struct DbEnt { int off; unsigned char pad_0[8]; };
struct DbHdr {
    char pad_0[16];
    struct DbEnt ents[40];
};
/* A table's text: a group count, then a pointer to each group; a group is a 16-bit entry
   count, then entries of a length byte, the text and its NUL. */
struct PackedText {
    int count;
    unsigned char *groups[1];
};
struct Tab {
    char pad_1[14];
    unsigned short count;
    struct PackedText *text;
    int stride;
    char data[1];
};

void apply_part_commands(char *spec, char *part_data, unsigned int *cmds, struct DbHdr *db);
char *table_row(int table, int id, struct DbHdr *db);

struct PartLabel {
    short part;
    char *label;
};

struct PartLabelLink {
    int item;
    struct PartLabel *slot;
};

/* Tuning part category ID tables and string labels. */
extern unsigned char k_gtmain_tune_suspension_cat_ids[];
extern unsigned char k_gtmain_tune_engine_cat_ids[];
extern unsigned char k_gtmain_tune_drivetrain_cat_ids[];
extern unsigned char k_gtmain_tune_aspiration_cat_ids[];

extern char k_gt_tune_group_suspension[];
extern char k_gt_tune_group_engine[];
extern char k_gt_tune_group_drivetrain[];
extern char k_gt_tune_group_aspiration[];

extern char k_gt_tune_lbl_tires[];
extern char k_gt_tune_lbl_brake_type[];
extern char k_gt_tune_lbl_brake_controller[];
extern char k_gt_tune_lbl_suspension_type[];
extern char k_gt_tune_lbl_computer[];
extern char k_gt_tune_lbl_turbine_type[];
extern char k_gt_tune_lbl_na_tuning[];
extern char k_gt_tune_lbl_gear_type[];
extern char k_gt_tune_lbl_flywheel[];
extern char k_gt_tune_lbl_clutch[];
extern char k_gt_tune_lbl_drive_shaft[];
extern char k_gt_tune_lbl_muffler_air_filter[];
extern char k_gt_tune_lbl_intercooler[];
extern char k_gt_tune_lbl_front_stabilizer[];
extern char k_gt_tune_lbl_rear_stabilizer[];
extern char k_gt_tune_lbl_normal[];
extern char k_gt_tune_lbl_semi_r_hh[];
extern char k_gt_tune_lbl_semi_r_sh[];
extern char k_gt_tune_lbl_semi_r_hs[];
extern char k_gt_tune_lbl_semi_r_ss[];
extern char k_gt_tune_lbl_racing_hh[];
extern char k_gt_tune_lbl_racing_sh[];
extern char k_gt_tune_lbl_racing_hs[];
extern char k_gt_tune_lbl_racing_ss[];
extern char k_gt_tune_lbl_racing[];
extern char k_gt_tune_lbl_sports[];
extern char k_gt_tune_lbl_semi_racing[];
extern char k_gt_tune_lbl_racing_support[];
extern char k_gt_tune_lbl_soft[];
extern char k_gt_tune_lbl_medium[];
extern char k_gt_tune_lbl_hard[];
extern char k_gt_tune_lbl_tuned_rom[];
extern char k_gt_tune_lbl_spec1[];
extern char k_gt_tune_lbl_spec2[];
extern char k_gt_tune_lbl_spec3[];
extern char k_gt_tune_lbl_spec4[];
extern char k_gt_tune_lbl_stage1[];
extern char k_gt_tune_lbl_stage2[];
extern char k_gt_tune_lbl_stage3[];
extern char k_gt_tune_lbl_close[];
extern char k_gt_tune_lbl_super_close[];
extern char k_gt_tune_lbl_single[];
extern char k_gt_tune_lbl_twin[];
extern char k_gt_tune_lbl_triple[];
extern char k_gt_tune_lbl_carbon[];

extern char k_gt_tune_title_stabilizer[];
extern char k_gt_tune_title_brake_balance[];
extern char k_gt_tune_title_tires[];
extern char k_gt_tune_title_brake_type[];
extern char k_gt_tune_title_suspension_type[];
extern char k_gt_tune_title_computer[];
extern char k_gt_tune_title_turbine_type[];
extern char k_gt_tune_title_na_tuning[];
extern char k_gt_tune_title_gear_type[];
extern char k_gt_tune_title_flywheel[];
extern char k_gt_tune_title_clutch[];
extern char k_gt_tune_title_drive_shaft[];
extern char k_gt_tune_title_muffler[];
extern char k_gt_tune_title_intercooler[];
extern char k_gt_tune_desc_default_parts[];
extern char k_gt_tune_cur_tires[];
extern char k_gt_tune_cur_brake_type[];
extern char k_gt_tune_cur_brake_controller[];
extern char k_gt_tune_cur_suspension_type[];
extern char k_gt_tune_cur_stabilizers[];
extern char k_gt_tune_cur_computer[];
extern char k_gt_tune_cur_turbine_type[];
extern char k_gt_tune_cur_na_tuning[];
extern char k_gt_tune_cur_gear_type[];
extern char k_gt_tune_cur_flywheel[];
extern char k_gt_tune_cur_clutch[];
extern char k_gt_tune_cur_drive_shaft[];
extern char k_gt_tune_cur_muffler[];
extern char k_gt_tune_cur_intercooler[];
extern char k_gt_tune_desc_semi_racing_tires[];
extern char k_gt_tune_desc_racing_tires[];
extern char k_gt_tune_desc_carbon_brake_pads[];
extern char k_gt_tune_desc_brake_balance[];
extern char k_gt_tune_desc_susp_street_spec[];
extern char k_gt_tune_desc_susp_circuit_spec[];
extern char k_gt_tune_desc_susp_full_custom[];
extern char k_gt_tune_desc_stabilizer_roll[];
extern char k_gt_tune_desc_sports_computer[];
extern char k_gt_tune_desc_lightly_modified[];
extern char k_gt_tune_desc_turbo_racing[];
extern char k_gt_tune_desc_turbo_0_400[];
extern char k_gt_tune_desc_turbo_max_speed[];
extern char k_gt_tune_desc_na_light_racing[];
extern char k_gt_tune_desc_na_heavy_racing[];
extern char k_gt_tune_desc_gear_close_ratio[];
extern char k_gt_tune_desc_gear_super_close[];
extern char k_gt_tune_desc_gear_full_custom[];
extern char k_gt_tune_desc_flywheel_response[];
extern char k_gt_tune_desc_clutch_power[];
extern char k_gt_tune_desc_clutch_twin_blade[];
extern char k_gt_tune_desc_clutch_triple_blade[];
extern char k_gt_tune_desc_carbon_prop_shaft[];
extern char k_gt_tune_desc_muffler_sports[];
extern char k_gt_tune_desc_muffler_competition[];
extern char k_gt_tune_desc_muffler_racing[];
extern char k_gt_tune_desc_intercooler_high_cap[];
extern char k_gtmain_jp_help_downforce[];

#endif
