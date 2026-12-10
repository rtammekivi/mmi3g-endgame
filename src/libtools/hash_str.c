unsigned int h_hash(const unsigned char *s, unsigned int n) __asm__("FUN_00016f70");

unsigned int h_hash(const unsigned char *s, unsigned int n)
{
    unsigned int v = 0;
    if (s != 0) {
        unsigned int c = *s;
        v = c % n;
        if (c != 0) {
            while (*++s != 0)
                v = (v * 8 + *s) % n;
        }
    }
    return v;
}
