/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M08088658C1ERK3Tmpi=0x0808931c _ZN9M080d19f0C1ERK3Tmpi=0x080d295c _ZN9M080f2bc4C1ERK3Tmpi=0x080f3cec _ZN9M081cc294C1ERK3Tmpi=0x081ce278 _ZN9M081ce594C1ERK3Tmpi=0x081cf920 _ZN9M081d08d4C1ERK3Tmpi=0x081d27f0 _ZN9M081d635cC1ERK3Tmpi=0x081d79dc _ZN9M081dbc5cC1ERK3Tmpi=0x081dcd70 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3TmpD1Ev=0x0806b194 */
struct Tmp {
    int m[4];
    ~Tmp();
};
Tmp mkTmp(void *self) __asm__("FUN_0809313c");
struct M08088658 {
    char m[68];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08088658(const Tmp &t, int kind);
};
M08088658 *f08088658(void *self, int kind) __asm__("FUN_08088658");
M08088658 *f08088658(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M08088658(t, kind);
}

struct M080d19f0 {
    char m[96];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M080d19f0(const Tmp &t, int kind);
};
M080d19f0 *f080d19f0(void *self, int kind) __asm__("FUN_080d19f0");
M080d19f0 *f080d19f0(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M080d19f0(t, kind);
}

struct M080f2bc4 {
    char m[108];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M080f2bc4(const Tmp &t, int kind);
};
M080f2bc4 *f080f2bc4(void *self, int kind) __asm__("FUN_080f2bc4");
M080f2bc4 *f080f2bc4(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M080f2bc4(t, kind);
}

struct M081cc294 {
    char m[120];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M081cc294(const Tmp &t, int kind);
};
M081cc294 *f081cc294(void *self, int kind) __asm__("FUN_081cc294");
M081cc294 *f081cc294(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M081cc294(t, kind);
}

struct M081ce594 {
    char m[88];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M081ce594(const Tmp &t, int kind);
};
M081ce594 *f081ce594(void *self, int kind) __asm__("FUN_081ce594");
M081ce594 *f081ce594(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M081ce594(t, kind);
}

struct M081d08d4 {
    char m[72];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M081d08d4(const Tmp &t, int kind);
};
M081d08d4 *f081d08d4(void *self, int kind) __asm__("FUN_081d08d4");
M081d08d4 *f081d08d4(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M081d08d4(t, kind);
}

struct M081d635c {
    char m[112];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M081d635c(const Tmp &t, int kind);
};
M081d635c *f081d635c(void *self, int kind) __asm__("FUN_081d635c");
M081d635c *f081d635c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M081d635c(t, kind);
}

struct M081dbc5c {
    char m[124];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M081dbc5c(const Tmp &t, int kind);
};
M081dbc5c *f081dbc5c(void *self, int kind) __asm__("FUN_081dbc5c");
M081dbc5c *f081dbc5c(void *self, int kind)
{
    Tmp t = mkTmp(self);
    return new M081dbc5c(t, kind);
}
