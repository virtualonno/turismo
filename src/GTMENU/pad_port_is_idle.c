#if defined(VERSION_US) || defined(VERSION_EU)
int PadGetState(int port);

enum {
    PAD_IDLE_STATE_DISCON = 0,
    PAD_IDLE_STATE_FIND_CTP1 = 2,
    PAD_IDLE_STATE_STABLE = 6
};

int pad_port_is_idle(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case PAD_IDLE_STATE_DISCON:
    case PAD_IDLE_STATE_FIND_CTP1:
    case PAD_IDLE_STATE_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif
