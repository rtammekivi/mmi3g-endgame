/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R08820f80C1EPKc=0x08078b38 _ZN9R08820fa8C1EPKc=0x08078b38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08820f80 {
    int a[4];
    R08820f80(const char *);
};
extern const char s08820f80[] __asm__("d_09cfc8d0");
R08820f80 f08820f80() __asm__("FUN_08820f80");
R08820f80 f08820f80()
{
    return R08820f80(s08820f80);
}

struct R08820fa8 {
    int a[4];
    R08820fa8(const char *);
};
extern const char s08820fa8[] __asm__("d_09cfc8d4");
R08820fa8 f08820fa8() __asm__("FUN_08820fa8");
R08820fa8 f08820fa8()
{
    return R08820fa8(s08820fa8);
}
