/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned int gg_byte2(const unsigned int *w, int i) __asm__("FUN_081f8040");
unsigned int gg_byte1(const unsigned int *w, int i) __asm__("FUN_081f8060");
unsigned int gg_byte0(const unsigned int *w, int i) __asm__("FUN_081f8080");
unsigned int gg_nib6(const unsigned int *w) __asm__("FUN_081f80a0");
unsigned int gg_nib7(const unsigned int *w) __asm__("FUN_081f80c0");
unsigned int gg_nib4(const unsigned int *w) __asm__("FUN_081f80e0");
unsigned int gg_nib5(const unsigned int *w) __asm__("FUN_081f8100");
unsigned int gg_nib2(const unsigned int *w) __asm__("FUN_081f8120");
unsigned int gg_nib3(const unsigned int *w) __asm__("FUN_081f8140");
unsigned int gg_nib0(const unsigned int *w) __asm__("FUN_081f8160");
unsigned int gg_nib1(const unsigned int *w) __asm__("FUN_081f8180");

unsigned int gg_byte2(const unsigned int *w, int i)
{
    unsigned int v = w[i];
    v >>= 16;
    return (unsigned char)v;
}

unsigned int gg_byte1(const unsigned int *w, int i)
{
    unsigned int v = w[i];
    v >>= 8;
    return (unsigned char)v;
}

unsigned int gg_byte0(const unsigned int *w, int i)
{
    unsigned int v = w[i];
    return (unsigned char)v;
}

unsigned int gg_nib6(const unsigned int *w)
{
    return (*w >> 24) & 15;
}

unsigned int gg_nib7(const unsigned int *w)
{
    return (*w >> 28) & 15;
}

unsigned int gg_nib4(const unsigned int *w)
{
    return (*w >> 16) & 15;
}

unsigned int gg_nib5(const unsigned int *w)
{
    return (*w >> 20) & 15;
}

unsigned int gg_nib2(const unsigned int *w)
{
    return (*w >> 8) & 15;
}

unsigned int gg_nib3(const unsigned int *w)
{
    return (*w >> 12) & 15;
}

unsigned int gg_nib0(const unsigned int *w)
{
    return *w & 15;
}

unsigned int gg_nib1(const unsigned int *w)
{
    return (*w >> 4) & 15;
}
