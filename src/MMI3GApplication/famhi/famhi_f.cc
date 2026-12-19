/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9X08e7148cC1Ev=0x08e7144c _Znwj=0x0807e738 _ZN9X08e72610C1Ev=0x08e724dc _Znwj=0x0807e738 _ZN9X08e75d9cC1Ev=0x08e75d80 _Znwj=0x0807e738 _ZN9X08fd7810C1Ev=0x08fd77d8 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X08e7148c {
    X08e7148c();
    char m[4];
};
extern X08e7148c *inst08e7148c __asm__("d_09a5b230");
X08e7148c *f08e7148c() __asm__("FUN_08e7148c");
X08e7148c *f08e7148c()
{
    if (!inst08e7148c)
        inst08e7148c = new X08e7148c;
    return inst08e7148c;
}

struct X08e72610 {
    X08e72610();
    char m[104];
};
extern X08e72610 *inst08e72610 __asm__("d_09a5b234");
X08e72610 *f08e72610() __asm__("FUN_08e72610");
X08e72610 *f08e72610()
{
    if (!inst08e72610)
        inst08e72610 = new X08e72610;
    return inst08e72610;
}

struct X08e75d9c {
    X08e75d9c();
    char m[36];
};
extern X08e75d9c *inst08e75d9c __asm__("d_09a5b248");
X08e75d9c *f08e75d9c() __asm__("FUN_08e75d9c");
X08e75d9c *f08e75d9c()
{
    if (!inst08e75d9c)
        inst08e75d9c = new X08e75d9c;
    return inst08e75d9c;
}

struct X08fd7810 {
    X08fd7810();
    char m[4];
};
extern X08fd7810 *inst08fd7810 __asm__("d_09a5cbcc");
X08fd7810 *f08fd7810() __asm__("FUN_08fd7810");
X08fd7810 *f08fd7810()
{
    if (!inst08fd7810)
        inst08fd7810 = new X08fd7810;
    return inst08fd7810;
}
