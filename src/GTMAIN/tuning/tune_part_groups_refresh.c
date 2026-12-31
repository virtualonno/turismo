void tune_group_refresh_labels(int group);
void tune_part_groups_refresh(void)
{
    int group_idx;

    group_idx = 0;
    do {
        tune_group_refresh_labels(group_idx);
        ++group_idx;
    } while ((unsigned char)(group_idx < 4) != 0);
}
