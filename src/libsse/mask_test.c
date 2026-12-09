int mask_test(unsigned n)
{
    if (n <= 18) {
        unsigned bit = 1 << n;
        if ((bit & 0x7f200) != 0)
            return 1;
    }
    return 0;
}
