/* The course table index of a course code string, and a car's machine name. */
#ifdef VERSION_EU
extern int g_gtos_eu_sysdat_car_names;
int car_table_count();
int car_display_name(int index);
char *pstr_skip(char *p, int count);
int strcmp();

int course_index(char *name)
{
    int count;
    int i;
    int stack_slot[2];

    count = car_table_count();
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(name, car_display_name(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}

int machine_name(int car)
{
    return (int)(pstr_skip((char *)g_gtos_eu_sysdat_car_names, car) + 1);
}
#endif
