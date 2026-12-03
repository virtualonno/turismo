#if defined(VERSION_US) || defined(VERSION_EU)
int lcg_next(int seed_ptr)
{
    int seed;
    int v2;

    seed = *(int *)seed_ptr;
    v2 = seed + (seed << 4) + 0x11;
    *(int *)seed_ptr = v2;
    return v2;
}
#endif
