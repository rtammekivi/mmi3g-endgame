/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0845eb80C1ERK3Tmpi=0x0845f878 _ZN9M084cebc0C1ERK3Tmpi=0x084d09cc _ZN9M088d2b7cC1ERK3Tmpi=0x088d34b0 _ZN9M088d3d28C1ERK3Tmpi=0x088d46b8 _ZN9M0895d830C1ERK3Tmpi=0x0895ed60 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3TmpD1Ev=0x0806b194 */
struct Tmp {
    int m[4];
    ~Tmp();
};
Tmp mkTmp(void *self) __asm__("FUN_0809313c");
struct M0845eb80 {
    char m[76];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0845eb80(const Tmp &t, int kind);
};
M0845eb80 *f0845eb80(void *self, int kind) __asm__("FUN_0845eb80");
M0845eb80 *f0845eb80(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0845eb80(t, kind);
}

struct M084cebc0 {
    char m[104];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M084cebc0(const Tmp &t, int kind);
};
M084cebc0 *f084cebc0(void *self, int kind) __asm__("FUN_084cebc0");
M084cebc0 *f084cebc0(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M084cebc0(t, kind);
}

struct M088d2b7c {
    char m[64];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M088d2b7c(const Tmp &t, int kind);
};
M088d2b7c *f088d2b7c(void *self, int kind) __asm__("FUN_088d2b7c");
M088d2b7c *f088d2b7c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M088d2b7c(t, kind);
}

struct M088d3d28 {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M088d3d28(const Tmp &t, int kind);
};
M088d3d28 *f088d3d28(void *self, int kind) __asm__("FUN_088d3d28");
M088d3d28 *f088d3d28(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M088d3d28(t, kind);
}

struct M0895d830 {
    char m[68];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0895d830(const Tmp &t, int kind);
};
M0895d830 *f0895d830(void *self, int kind) __asm__("FUN_0895d830");
M0895d830 *f0895d830(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0895d830(t, kind);
}
