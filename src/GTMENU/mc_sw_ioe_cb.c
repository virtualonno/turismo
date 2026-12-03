void mc_event_set_flag(unsigned short flag_bits);
int mc_sw_ioe_cb(void)
{
    mc_event_set_flag(1);
}


int mc_sw_error_cb(void)
{
    mc_event_set_flag(2);
}


int mc_sw_timeout_cb(void)
{
    mc_event_set_flag(4);
}


int mc_sw_new_cb(void)
{
    mc_event_set_flag(8);
}


int mc_hw_ioe_cb(void)
{
    mc_event_set_flag(0x10);
}


int mc_hw_error_cb(void)
{
    mc_event_set_flag(0x20);
}


int mc_hw_timeout_cb(void)
{
    mc_event_set_flag(0x40);
}


int mc_hw_new_cb(void)
{
    mc_event_set_flag(0x80);
}
