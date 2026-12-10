static const unsigned short tab[32] = {
    1, 1, 2, 2, 4, 4, 4, 8,
    0, 8, 0, 2, 4, 4, 8, 0x20,
    0xc, 1, 1, 4, 4, 4, 4, 4,
    4, 1, 4, 4, 4, 4, 4, 4
};

unsigned table_lookup(int i)
{
    unsigned r = 0;

    if (i <= 31)
        r = tab[i];
    return r;
}
