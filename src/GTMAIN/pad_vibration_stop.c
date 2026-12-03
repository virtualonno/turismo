void pad_set_actuator(int port, int small_motor, int large_motor);

void stop_all_pad_vibration(void)
{
    pad_set_actuator(0, 0, 0);
    pad_set_actuator(4, 0, 0);
}
