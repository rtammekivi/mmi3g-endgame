/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrvLine {
    int used;
    char pad4[0x16c - 0x4];
};

struct GPhoneSrv {
    char pad0[0x3684];
    struct GPhoneSrvLine lines[7];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (out == 0)
        ret = -201;
    else
        *out = d->lines;
    return ret;
}
