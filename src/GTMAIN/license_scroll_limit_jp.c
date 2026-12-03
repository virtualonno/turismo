int license_description_scroll_limit(int *lines)
{
    int n = 0;
    while (*lines != 0) {
        lines++;
        n++;
    }
    n -= 7;
    if (n < 0) {
        n = 0;
    }
    return n;
}
