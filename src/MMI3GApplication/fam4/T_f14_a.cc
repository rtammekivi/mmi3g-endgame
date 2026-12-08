/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M086bfbf8C1ERK3Tmpi=0x086c04f4 _ZN9M086c2d6cC1ERK3Tmpi=0x086c49f8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3TmpD1Ev=0x0806b194 */
struct Tmp {
    int m[4];
    ~Tmp();
};
Tmp mkTmp(void *self) __asm__("FUN_0809313c");
struct M086bfbf8 {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086bfbf8(const Tmp &t, int kind);
};
M086bfbf8 *f086bfbf8(void *self, int kind) __asm__("FUN_086bfbf8");
M086bfbf8 *f086bfbf8(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M086bfbf8(t, kind);
}

struct M086c2d6c {
    char m[96];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086c2d6c(const Tmp &t, int kind);
};
M086c2d6c *f086c2d6c(void *self, int kind) __asm__("FUN_086c2d6c");
M086c2d6c *f086c2d6c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M086c2d6c(t, kind);
}
