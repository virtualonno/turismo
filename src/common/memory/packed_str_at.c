/* system.dat string table: each string is a length byte and its text; the idx'th string. */
char *packed_str_at(char *table, int idx)
{
    unsigned char len;
    int step;   /* separate step local preserves addiu/addu scheduling inside the loop */

    if (idx != 0) {
        do {
            len = *(unsigned char *)table;
            idx -= 1;
            step = len + 1;
            table += step;
        } while (idx != 0);
    }
    return table;
}

/* system.dat list table: each list is a count byte and that many 16-bit values; the idx'th list. */
char *packed_u16_list_at(char *table, int idx)
{
    unsigned char count;
    int step;   /* separate step local preserves shift/add scheduling inside the loop */

    if (idx != 0) {
        do {
            count = *(unsigned char *)table;
            idx -= 1;
            step = (count << 1) + 1;
            table += step;
        } while (idx != 0);
    }
    return table;
}
