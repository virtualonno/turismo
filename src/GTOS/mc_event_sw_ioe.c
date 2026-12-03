int mc_event_set_flag();

int mc_event_sw_ioe(void)
{
    return mc_event_set_flag(1);
}


int mc_event_sw_err(void)
{
    return mc_event_set_flag(2);
}


int mc_event_sw_timeout(void)
{
    return mc_event_set_flag(4);
}


int mc_event_sw_new(void)
{
    return mc_event_set_flag(8);
}


int mc_event_hw_ioe(void)
{
    return mc_event_set_flag(0x10);
}


int mc_event_hw_err(void)
{
    return mc_event_set_flag(0x20);
}


int mc_event_hw_timeout(void)
{
    return mc_event_set_flag(0x40);
}


int mc_event_hw_new(void)
{
    return mc_event_set_flag(0x80);
}
