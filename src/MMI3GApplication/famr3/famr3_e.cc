/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1EPK2Xb=0x08609b84 */
struct Xb;
struct Rb {
    Rb(const char *s);
    Rb(const Xb *p);
    ~Rb();
    int m;
};
struct L0868e20c;
int cnt0868e20c(L0868e20c *l) __asm__("FUN_0868da54");
void *at0868e20c(L0868e20c *l, int i) __asm__("FUN_0868e1f4");
char *obj0868e20c(void *p) __asm__("FUN_0868d898");
extern const char str0868e20c[] __asm__("d_095be0d0");
struct T0868e20c {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e20c *l() { return (L0868e20c *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868e20c");
};
Rb T0868e20c::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e20c(l()))
        return Rb((Xb *)(obj0868e20c(at0868e20c(l(), i)) + 32));
    return Rb(str0868e20c);
}

struct L0868e28c;
int cnt0868e28c(L0868e28c *l) __asm__("FUN_0868da54");
void *at0868e28c(L0868e28c *l, int i) __asm__("FUN_0868e1f4");
char *obj0868e28c(void *p) __asm__("FUN_0868d898");
extern const char str0868e28c[] __asm__("d_095be0d0");
struct T0868e28c {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e28c *l() { return (L0868e28c *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868e28c");
};
Rb T0868e28c::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e28c(l()))
        return Rb((Xb *)(obj0868e28c(at0868e28c(l(), i)) + 20));
    return Rb(str0868e28c);
}

struct L0868fd10;
int cnt0868fd10(L0868fd10 *l) __asm__("FUN_0868f558");
void *at0868fd10(L0868fd10 *l, int i) __asm__("FUN_0868fcf8");
char *obj0868fd10(void *p) __asm__("FUN_0868f39c");
extern const char str0868fd10[] __asm__("d_095be1c4");
struct T0868fd10 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868fd10 *l() { return (L0868fd10 *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868fd10");
};
Rb T0868fd10::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868fd10(l()))
        return Rb((Xb *)(obj0868fd10(at0868fd10(l(), i)) + 32));
    return Rb(str0868fd10);
}

struct L0868fd90;
int cnt0868fd90(L0868fd90 *l) __asm__("FUN_0868f558");
void *at0868fd90(L0868fd90 *l, int i) __asm__("FUN_0868fcf8");
char *obj0868fd90(void *p) __asm__("FUN_0868f39c");
extern const char str0868fd90[] __asm__("d_095be1c4");
struct T0868fd90 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868fd90 *l() { return (L0868fd90 *)((char *)this + 16); }
    Rb a(int i) __asm__("FUN_0868fd90");
};
Rb T0868fd90::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868fd90(l()))
        return Rb((Xb *)(obj0868fd90(at0868fd90(l(), i)) + 20));
    return Rb(str0868fd90);
}
