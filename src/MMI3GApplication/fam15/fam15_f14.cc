/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M08d2238cC1ERK3Tmpi=0x08d22c2c _ZN9M08d22dd8C1ERK3Tmpi=0x08d23924 _ZN9M08da4970C1ERK3Tmpi=0x0810f100 _ZN9M08dd2874C1ERK3Tmpi=0x08180c0c _ZN9M08de7c5cC1ERK3Tmpi=0x08de8e04 _ZN9M08dea28cC1ERK3Tmpi=0x08deb384 _ZN9M08deecb4C1ERK3Tmpi=0x08def850 _ZN9M08e451c0C1ERK3Tmpi=0x08e45cb4 _ZN9M08e4a61cC1ERK3Tmpi=0x081b3be8 _ZN9M08e4bbecC1ERK3Tmpi=0x08e4cc64 _ZN9M08e4d640C1ERK3Tmpi=0x08e4e234 _ZN9M08f5a3d4C1ERK3Tmpi=0x0832fd40 _ZN9M0902a480C1ERK3Tmpi=0x0902b1d0 _ZN9M0902dedcC1ERK3Tmpi=0x0902e864 _ZN9M0902efa8C1ERK3Tmpi=0x0902f95c _ZN9M090304ecC1ERK3Tmpi=0x08526eb8 _ZN9M090316dcC1ERK3Tmpi=0x09032240 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3TmpD1Ev=0x0806b194 */
struct Tmp {
    int m[4];
    ~Tmp();
};
Tmp mkTmp(void *self) __asm__("FUN_0809313c");
struct M08d2238c {
    char m[124];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08d2238c(const Tmp &t, int kind);
};
M08d2238c *f08d2238c(void *self, int kind) __asm__("FUN_08d2238c");
M08d2238c *f08d2238c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08d2238c(t, kind);
}

struct M08d22dd8 {
    char m[80];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08d22dd8(const Tmp &t, int kind);
};
M08d22dd8 *f08d22dd8(void *self, int kind) __asm__("FUN_08d22dd8");
M08d22dd8 *f08d22dd8(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08d22dd8(t, kind);
}

struct M08da4970 {
    char m[120];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08da4970(const Tmp &t, int kind);
};
M08da4970 *f08da4970(void *self, int kind) __asm__("FUN_08da4970");
M08da4970 *f08da4970(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08da4970(t, kind);
}

struct M08dd2874 {
    char m[116];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08dd2874(const Tmp &t, int kind);
};
M08dd2874 *f08dd2874(void *self, int kind) __asm__("FUN_08dd2874");
M08dd2874 *f08dd2874(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08dd2874(t, kind);
}

struct M08de7c5c {
    char m[112];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08de7c5c(const Tmp &t, int kind);
};
M08de7c5c *f08de7c5c(void *self, int kind) __asm__("FUN_08de7c5c");
M08de7c5c *f08de7c5c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08de7c5c(t, kind);
}

struct M08dea28c {
    char m[100];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08dea28c(const Tmp &t, int kind);
};
M08dea28c *f08dea28c(void *self, int kind) __asm__("FUN_08dea28c");
M08dea28c *f08dea28c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08dea28c(t, kind);
}

struct M08deecb4 {
    char m[88];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08deecb4(const Tmp &t, int kind);
};
M08deecb4 *f08deecb4(void *self, int kind) __asm__("FUN_08deecb4");
M08deecb4 *f08deecb4(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08deecb4(t, kind);
}

struct M08e451c0 {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08e451c0(const Tmp &t, int kind);
};
M08e451c0 *f08e451c0(void *self, int kind) __asm__("FUN_08e451c0");
M08e451c0 *f08e451c0(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08e451c0(t, kind);
}

struct M08e4a61c {
    char m[96];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08e4a61c(const Tmp &t, int kind);
};
M08e4a61c *f08e4a61c(void *self, int kind) __asm__("FUN_08e4a61c");
M08e4a61c *f08e4a61c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08e4a61c(t, kind);
}

struct M08e4bbec {
    char m[100];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08e4bbec(const Tmp &t, int kind);
};
M08e4bbec *f08e4bbec(void *self, int kind) __asm__("FUN_08e4bbec");
M08e4bbec *f08e4bbec(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08e4bbec(t, kind);
}

struct M08e4d640 {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08e4d640(const Tmp &t, int kind);
};
M08e4d640 *f08e4d640(void *self, int kind) __asm__("FUN_08e4d640");
M08e4d640 *f08e4d640(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08e4d640(t, kind);
}

struct M08f5a3d4 {
    char m[100];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08f5a3d4(const Tmp &t, int kind);
};
M08f5a3d4 *f08f5a3d4(void *self, int kind) __asm__("FUN_08f5a3d4");
M08f5a3d4 *f08f5a3d4(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08f5a3d4(t, kind);
}

struct M0902a480 {
    char m[88];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0902a480(const Tmp &t, int kind);
};
M0902a480 *f0902a480(void *self, int kind) __asm__("FUN_0902a480");
M0902a480 *f0902a480(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0902a480(t, kind);
}

struct M0902dedc {
    char m[76];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0902dedc(const Tmp &t, int kind);
};
M0902dedc *f0902dedc(void *self, int kind) __asm__("FUN_0902dedc");
M0902dedc *f0902dedc(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0902dedc(t, kind);
}

struct M0902efa8 {
    char m[72];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0902efa8(const Tmp &t, int kind);
};
M0902efa8 *f0902efa8(void *self, int kind) __asm__("FUN_0902efa8");
M0902efa8 *f0902efa8(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M0902efa8(t, kind);
}

struct M090304ec {
    char m[116];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M090304ec(const Tmp &t, int kind);
};
M090304ec *f090304ec(void *self, int kind) __asm__("FUN_090304ec");
M090304ec *f090304ec(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M090304ec(t, kind);
}

struct M090316dc {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M090316dc(const Tmp &t, int kind);
};
M090316dc *f090316dc(void *self, int kind) __asm__("FUN_090316dc");
M090316dc *f090316dc(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M090316dc(t, kind);
}
