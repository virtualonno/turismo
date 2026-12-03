#if defined(VERSION_US) || defined(VERSION_EU)
/* Whether one of the eight controller ports has settled: nothing connected, or a state libpad stays in. */
int PadGetState(int port);
enum {
    PAD_SETTLED_DISCON = 0,
    PAD_SETTLED_FIND_CTP1 = 2,
    PAD_SETTLED_STABLE = 6
};

int pad_port_settled(int port)
{
    int tap = port & 4;

    switch (PadGetState((port ^ tap) | (tap << 2))) {
    case PAD_SETTLED_DISCON:
    case PAD_SETTLED_FIND_CTP1:
    case PAD_SETTLED_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif
