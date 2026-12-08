/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop  -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 _ZN5A0865C1ERKS_=0x08609b84 _ZN9S0865bb20C2ERKS_=0x0865bb20 _ZN9S0865c06cC1ERKiRKs=0x0865c06c _ZN9S0865c06cD1Ev=0x0865c084 _ZN9S0865bea8C1ERKiRKc=0x0865bea8 _ZN9S0865bea8D1Ev=0x0865bec0 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info[] __asm__("d_09ce3c30");

void f086752ec(char *self, int v) __asm__("FUN_086752ec");
void f086752ec(char *self, int v)
{
    G g(info);
    *(int *)(self + 0x444) = v;
}
void f0867809c(char *self, char v) __asm__("FUN_0867809c");
void f0867809c(char *self, char v)
{
    G g(info);
    *(char *)(self + 0x338) = v;
}
void f0867becc(char *self, int v) __asm__("FUN_0867becc");
void f0867becc(char *self, int v)
{
    G g(info);
    *(int *)(self + 0x400) = v;
}

struct A0865 {
    char m[12];
    A0865(const A0865 &);
};
struct R08676234 {
    A0865 a;
};
A0865 f08676234(char *self) __asm__("FUN_08676234");
A0865 f08676234(char *self)
{
    G g(info);
    return *(A0865 *)(self + 0x448);
}
A0865 f086762cc(char *self) __asm__("FUN_086762cc");
A0865 f086762cc(char *self)
{
    G g(info);
    return *(A0865 *)(self + 0x454);
}

struct S0865bb20 {
    A0865 a;
    char c;
    int x;
    S0865bb20(const S0865bb20 &o);
};
S0865bb20::S0865bb20(const S0865bb20 &o) : a(o.a), c(o.c), x(o.x)
{
}

struct S0865c06c {
    char m[8];
    S0865c06c(const int &x, const short &y);
    ~S0865c06c();
};
int g08660364(char *, S0865c06c *) __asm__("FUN_0866030c");
int f08660364(char *self, const int &k) __asm__("FUN_08660364");
int f08660364(char *self, const int &k)
{
    S0865c06c r(k, (short)0);
    return g08660364(self, &r);
}
struct S0865bea8 {
    char m[8];
    S0865bea8(const int &x, const char &y);
    ~S0865bea8();
};
int g086617e8(char *, S0865bea8 *) __asm__("FUN_08661790");
int f086617e8(char *self, const int &k) __asm__("FUN_086617e8");
int f086617e8(char *self, const int &k)
{
    S0865bea8 r(k, (char)0);
    return g086617e8(self, &r);
}

