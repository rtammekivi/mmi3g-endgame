/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct MatcherData {
    char pad0[36];
    int f36;
};

int Matcher_GetF36(struct MatcherData *d) __asm__("FUN_0807d1c4");

int Matcher_GetF36(struct MatcherData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f36;
    return r;
}
