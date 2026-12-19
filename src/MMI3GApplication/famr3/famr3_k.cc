/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1ERKS_=0x08609b84 */
struct Rb {
    Rb(const char *s);
    Rb(const Rb &p);
    ~Rb();
    int m;
};
struct L0868e964;
int cnt0868e964(L0868e964 *l) __asm__("FUN_0868da54");
void *at0868e964(L0868e964 *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e964(void *p) __asm__("FUN_0868d898");
int cnt20868e964(char *l) __asm__("FUN_0868da30");
void *at20868e964(char *l, int i) __asm__("FUN_0868e448");
char *obj20868e964(void *p) __asm__("FUN_0868d8c4");
extern const char str0868e964[] __asm__("d_095be0d0");
struct T0868e964 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e964 *l() { return (L0868e964 *)((char *)this + 16); }
    Rb a(int j, int i) __asm__("FUN_0868e964");
};
Rb T0868e964::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e964(l())) {
        if (j < cnt20868e964(obj0868e964(at0868e964(l(), i)) + 48))
            return *(Rb *)(obj20868e964(at20868e964(obj0868e964(at0868e964(l(), i)) + 48, j)));
    }
    return Rb(str0868e964);
}

struct L08690478;
int cnt08690478(L08690478 *l) __asm__("FUN_0868f558");
void *at08690478(L08690478 *l, int i) __asm__("FUN_0868fbfc");
char *obj08690478(void *p) __asm__("FUN_0868f39c");
int cnt208690478(char *l) __asm__("FUN_0868f534");
void *at208690478(char *l, int i) __asm__("FUN_0868ff4c");
char *obj208690478(void *p) __asm__("FUN_0868f3c8");
extern const char str08690478[] __asm__("d_095be1c4");
struct T08690478 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L08690478 *l() { return (L08690478 *)((char *)this + 16); }
    Rb a(int j, int i) __asm__("FUN_08690478");
};
Rb T08690478::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt08690478(l())) {
        if (j < cnt208690478(obj08690478(at08690478(l(), i)) + 48))
            return *(Rb *)(obj208690478(at208690478(obj08690478(at08690478(l(), i)) + 48, j)));
    }
    return Rb(str08690478);
}
