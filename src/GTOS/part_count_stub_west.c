#ifdef VERSION_WEST
int car_db_section_count(void)
{
    return 0;
}
#ifdef VERSION_EU
int get_part_count(void)
{
    return 0;
}
asm("	.globl	get_car_name_stub
get_car_name_stub = get_part_count
");
#endif
#endif
