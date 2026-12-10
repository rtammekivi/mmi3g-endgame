int Latin1_stricmp(const unsigned char *a, const unsigned char *b, int *out)
{
    unsigned int c1, c2;

    if ((a == 0 || b == 0) || out == 0)
        return 0x501;
    for (;;) {
        c1 = *a;
        c2 = *b;
        if ((c1 - 65 <= 25) | (c1 - 192 <= 22) || c1 - 216 <= 6)
            c1 += 32;
        if ((c2 - 65 <= 25) | (c2 - 192 <= 22) || c2 - 216 <= 6)
            c2 += 32;
        if ((c1 != c2) | (c1 == 0)) {
            *out = c1 - c2;
            return 0;
        }
        a++;
        b++;
    }
}
