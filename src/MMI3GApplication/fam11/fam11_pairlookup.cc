/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R0865f2b8C1ERKiS1_=0x8121294 _ZN9R0865f2b8D1Ev=0x81135f0 _ZN9R0865fdb0C1ERKiS1_=0x865bdf4 _ZN9R0865fdb0D1Ev=0x865be0a _ZN9R086610c8C1ERKiS1_=0x865bdac _ZN9R086610c8D1Ev=0x865bdc2 */
struct R0865f2b8 {
    char m[8];
    R0865f2b8(const int &, const int &);
    ~R0865f2b8();
};
int g0865f2b8(char *, R0865f2b8 *) __asm__("FUN_0865f260");
int f0865f2b8(char *self, const int &k) __asm__("FUN_0865f2b8");
int f0865f2b8(char *self, const int &k)
{
    int z = 0;
    R0865f2b8 r(k, z);
    return g0865f2b8(self, &r);
}

struct R0865fdb0 {
    char m[8];
    R0865fdb0(const int &, const int &);
    ~R0865fdb0();
};
int g0865fdb0(char *, R0865fdb0 *) __asm__("FUN_0865fd58");
int f0865fdb0(char *self, const int &k) __asm__("FUN_0865fdb0");
int f0865fdb0(char *self, const int &k)
{
    int z = 0;
    R0865fdb0 r(k, z);
    return g0865fdb0(self, &r);
}

struct R086610c8 {
    char m[8];
    R086610c8(const int &, const int &);
    ~R086610c8();
};
int g086610c8(char *, R086610c8 *) __asm__("FUN_08661070");
int f086610c8(char *self, const int &k) __asm__("FUN_086610c8");
int f086610c8(char *self, const int &k)
{
    int z = 0;
    R086610c8 r(k, z);
    return g086610c8(self, &r);
}

