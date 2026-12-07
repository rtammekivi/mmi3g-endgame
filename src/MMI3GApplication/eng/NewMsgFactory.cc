/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0852bd70C1ERK3Tmpi=0x0852e274 _ZN9M0853806cC1ERK3Tmpi=0x08538ef4 _ZN9M0853fd38C1ERK3Tmpi=0x08540a74 _ZN9M089bdcf0C1ERK3Tmpi=0x089bf664 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3TmpD1Ev=0x0806b194 */
struct Tmp {
    int m[4];
    ~Tmp();
};
Tmp mkTmp(void *self) __asm__("FUN_0809313c");
struct M0852bd70 {
    char m[100];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0852bd70(const Tmp &t, int kind);
};
M0852bd70 *f0852bd70(void *self, int kind) __asm__("FUN_0852bd70");
M0852bd70 *f0852bd70(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0852bd70(t, kind);
}

struct M0853806c {
    char m[84];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0853806c(const Tmp &t, int kind);
};
M0853806c *f0853806c(void *self, int kind) __asm__("FUN_0853806c");
M0853806c *f0853806c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0853806c(t, kind);
}

struct M0853fd38 {
    char m[96];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0853fd38(const Tmp &t, int kind);
};
M0853fd38 *f0853fd38(void *self, int kind) __asm__("FUN_0853fd38");
M0853fd38 *f0853fd38(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0853fd38(t, kind);
}

struct M089bdcf0 {
    char m[64];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M089bdcf0(const Tmp &t, int kind);
};
M089bdcf0 *f089bdcf0(void *self, int kind) __asm__("FUN_089bdcf0");
M089bdcf0 *f089bdcf0(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M089bdcf0(t, kind);
}
