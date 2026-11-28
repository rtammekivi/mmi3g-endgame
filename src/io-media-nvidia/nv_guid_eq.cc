/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" int memcmp(const void *a, const void *b, unsigned n);

struct fn_guid {
    unsigned d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8] __attribute__((aligned(4)));
    fn_guid();
};

bool fn_guid_eq(const fn_guid *a, const fn_guid *b) __asm__("FUN_08183d60");
bool fn_guid_eq(const fn_guid *a, const fn_guid *b)
{
    bool r = false;
    if (a->d1 == b->d1 && *(const unsigned *)&a->d2 == *(const unsigned *)&b->d2
        && memcmp(a->d4, b->d4, 8) == 0)
        r = true;
    return r;
}

void fn_guid_vtt1(void **p, void **vtt)
{
    void *v = vtt[0];
    *p = v;
    *(void **)((char *)p + *(int *)((char *)v - 28)) = vtt[1];
}
