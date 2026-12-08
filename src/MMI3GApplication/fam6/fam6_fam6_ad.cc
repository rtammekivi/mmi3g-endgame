/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char s108865068[] __asm__("s_09674b10");
extern const char s208865068[] __asm__("s_09674b18");
extern const char *const d08865068 __asm__("s_09a3bb34");
const char *f08865068(int k) __asm__("FUN_08865068");
const char *f08865068(int k)
{
    if (k == 0)
        return s108865068;
    if (k == 1)
        return s208865068;
    return d08865068;
}

extern const char s108865160[] __asm__("d_09674b70");
extern const char s208865160[] __asm__("s_09674b74");
extern const char *const d08865160 __asm__("s_09a3bb34");
const char *f08865160(int k) __asm__("FUN_08865160");
const char *f08865160(int k)
{
    if (k == 0)
        return s108865160;
    if (k == 1)
        return s208865160;
    return d08865160;
}

extern const char s1088721b4[] __asm__("s_0967c314");
extern const char s2088721b4[] __asm__("s_0967c31c");
extern const char *const d088721b4 __asm__("d_09a3bb6c");
const char *f088721b4(int k) __asm__("FUN_088721b4");
const char *f088721b4(int k)
{
    if (k == 0)
        return s1088721b4;
    if (k == 1)
        return s2088721b4;
    return d088721b4;
}
