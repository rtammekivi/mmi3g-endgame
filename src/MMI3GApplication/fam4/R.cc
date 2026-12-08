/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R086bec20C1Eii=0x08084d62 _ZN9R086bf7c4C1Eii=0x08084d62 _ZN9R086c1380C1Eii=0x08084d62 _ZN9R086f0834C1Eii=0x08084d62 _ZN9R086f9910C1Eii=0x08084d62 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R086bec20 {
    int a[4];
    R086bec20(int, int);
};
R086bec20 f086bec20() __asm__("FUN_086bec20");
R086bec20 f086bec20()
{
    return R086bec20(0, 1);
}

struct R086bf7c4 {
    int a[4];
    R086bf7c4(int, int);
};
R086bf7c4 f086bf7c4() __asm__("FUN_086bf7c4");
R086bf7c4 f086bf7c4()
{
    return R086bf7c4(0, 1);
}

struct R086c1380 {
    int a[4];
    R086c1380(int, int);
};
R086c1380 f086c1380() __asm__("FUN_086c1380");
R086c1380 f086c1380()
{
    return R086c1380(0, 1);
}

struct R086f0834 {
    int a[4];
    R086f0834(int, int);
};
R086f0834 f086f0834() __asm__("FUN_086f0834");
R086f0834 f086f0834()
{
    return R086f0834(1, 0);
}

struct R086f9910 {
    int a[4];
    R086f9910(int, int);
};
R086f9910 f086f9910() __asm__("FUN_086f9910");
R086f9910 f086f9910()
{
    return R086f9910(2, 3);
}
