/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf &Set(unsigned char h, unsigned char m, unsigned char s, unsigned char f) __asm__("FUN_08112e80");
};

NvHmsf &nv_hmsf_bcd(NvHmsf *t, unsigned v) __asm__("FUN_0828b260");

NvHmsf &nv_hmsf_bcd(NvHmsf *t, unsigned v)
{
    unsigned char h = (v >> 28 & 15) * 10 + (v >> 24 & 15);
    unsigned char m = (v >> 20 & 15) * 10 + (v >> 16 & 15);
    unsigned char s = (v >> 12 & 15) * 10 + (v >> 8 & 15);
    unsigned char f = (v >> 4 & 3) * 10 + (v & 15);
    unsigned w = v >> 6;
    __asm__ volatile ("" : : "r" (v));
    if ((w & 3) == 1)
        f *= 6;
    else
        f *= 5;
    return t->Set(h, m, s, f);
}
