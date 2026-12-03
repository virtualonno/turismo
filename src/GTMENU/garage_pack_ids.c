int garage_car_count();
int garage_get_car();

void garage_pack_car_ids(void)
{
    int count;
    int v2;
    int v3;
    unsigned short v4;
    int frame_slots[2];

    count = garage_car_count();
    if (count > 0) {
        v2 = 0;
        do {
            v3 = garage_get_car(v2);
            v4 = *(unsigned short *)v3;
            ++v2;
            *(short *)v3 = v4 + 1;
        } while ((unsigned char)(v2 < count) != 0);
    }
}
