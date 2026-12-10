int Hex_CS_To_Long(const char *s, unsigned int *out)
{
    unsigned int v = 0;
    unsigned int d;
    char c;

    if (out == 0 || s == 0)
        return 0x501;
    while (*s != 0) {
        if (v & 0xf0000000)
            return 0x501;
        c = *s;
        if ((unsigned char)(c - 48) <= 9)
            d = (unsigned char)c - 48;
        else if ((unsigned char)(c - 65) <= 5)
            d = (unsigned char)c - 55;
        else if ((unsigned char)(c - 97) <= 5)
            d = (unsigned char)c - 87;
        else
            return 0x501;
        v = (v << 4) | d;
        s++;
    }
    *out = v;
    return 0;
}
