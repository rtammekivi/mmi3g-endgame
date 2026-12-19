/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1EPK2Xb=0x08609b84 */
struct Xb;
struct Rb {
    Rb(const char *s);
    Rb(const Xb *p);
    ~Rb();
    int m;
};
struct L0868e3a0;
int cnt0868e3a0(L0868e3a0 *l) __asm__("FUN_0868da54");
void *at0868e3a0(L0868e3a0 *l, int i) __asm__("FUN_0868e1f4");
char *obj0868e3a0(void *p) __asm__("FUN_0868d898");
extern const char str0868e3a0[] __asm__("d_095be0d0");
struct T0868e3a0 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e3a0 *l() { return (L0868e3a0 *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868e3a0");
};
Rb T0868e3a0::a(int i)
{
    if (i < cnt0868e3a0(l()))
        return Rb((Xb *)obj0868e3a0(at0868e3a0(l(), i)));
    return Rb(str0868e3a0);
}

struct L0868fea4;
int cnt0868fea4(L0868fea4 *l) __asm__("FUN_0868f558");
void *at0868fea4(L0868fea4 *l, int i) __asm__("FUN_0868fcf8");
char *obj0868fea4(void *p) __asm__("FUN_0868f39c");
extern const char str0868fea4[] __asm__("d_095be1c4");
struct T0868fea4 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868fea4 *l() { return (L0868fea4 *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868fea4");
};
Rb T0868fea4::a(int i)
{
    if (i < cnt0868fea4(l()))
        return Rb((Xb *)obj0868fea4(at0868fea4(l(), i)));
    return Rb(str0868fea4);
}
