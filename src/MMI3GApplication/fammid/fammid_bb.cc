/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R083293d4C1Ev=0x083274e4 _ZN9R083293d4C1Eii=0x08327484 _ZN9R08329414C1Ev=0x08327dec _ZN9R08329414C1Eii=0x08327d68 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R083293d4 {
    R083293d4();
    R083293d4(int v, int k);
    R083293d4(const R083293d4 &o);
    int m[2];
};
R083293d4 f083293d4(const char *p) __asm__("FUN_083293d4");
R083293d4 f083293d4(const char *p)
{
    if (*p == 13)
        return R083293d4(*(int *)(p + 4), 1);
    return R083293d4();
}

struct R08329414 {
    R08329414();
    R08329414(int v, int k);
    R08329414(const R08329414 &o);
    int m[2];
};
R08329414 f08329414(const char *p) __asm__("FUN_08329414");
R08329414 f08329414(const char *p)
{
    if (*p == 14)
        return R08329414(*(int *)(p + 4), 1);
    return R08329414();
}
