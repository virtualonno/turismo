void *garage_get_car(int slot_index);
int garage_get_current_car();
int car_db_get_table(int idx);
int car_logo_load(const char *name);

int car_logo_load_current(void)
{
    int logo_table;
    int v2;
    int v3;
    int v4;

    logo_table = car_db_get_table(0xd) + 0x18;
    if (garage_get_current_car() >= 0) {
        v3 = garage_get_current_car();
        v4 = *(unsigned short *)garage_get_car(v3) & 0xfff;
        v2 = car_logo_load(logo_table + ((v4 << 3) - v4 << 6));
    } else {
        v2 = 0;
    }
    return v2;
}
