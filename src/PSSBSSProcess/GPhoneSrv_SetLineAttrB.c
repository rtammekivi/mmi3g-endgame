/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrvLine {
    char pad0[0x154];
    int attrA;
    int attrB;
    int attrC;
    char pad160[0x16c - 0x160];
};

struct GPhoneSrv {
    char pad0[0x3684];
    struct GPhoneSrvLine lines[7];
};

int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");

int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v)
{
    unsigned int i = idx - 1;
    int ret = 0;

    if (d == 0)
        return -9999;
    if (i > 6)
        ret = -201;
    else
        d->lines[i].attrB = v;
    return ret;
}
