typedef struct UdNames {
    void *f0;
    void *f4;
    const unsigned char **names;
} UdNames;

extern int UTF8_Decode(const unsigned char **p, unsigned int *c);

unsigned int FUN_00021f64(UdNames *h, int i)
{
    const unsigned char *p;
    unsigned int c;

    p = h->names[i];
    p += *p + 2;
    UTF8_Decode(&p, &c);
    return c;
}
