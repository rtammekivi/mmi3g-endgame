/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1ERKS_=0x08609b84 */
struct Rb {
    Rb(const char *s);
    Rb(const Rb &p);
    ~Rb();
    int m;
};
struct L08693914;
int cnt08693914(L08693914 *l) __asm__("FUN_08692b28");
void *at08693914(L08693914 *l, int i) __asm__("FUN_086936a0");
char *obj08693914(void *p) __asm__("FUN_0869281c");
extern const char str08693914[] __asm__("d_095be304");
struct T08693914 {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L08693914 *l() { return (L08693914 *)((char *)this + 12); }
    Rb a(int i) __asm__("FUN_08693914");
};
Rb T08693914::a(int i)
{
    if (i == -1) {
        if (m80 >= 0 && m80 < cnt08693914(l()))
            return *(Rb *)obj08693914(at08693914(l(), m80));
    } else if (i >= 0 && i < cnt08693914(l()))
        return *(Rb *)obj08693914(at08693914(l(), i));
    return Rb(str08693914);
}

struct L086966ec;
int cnt086966ec(L086966ec *l) __asm__("FUN_08695900");
void *at086966ec(L086966ec *l, int i) __asm__("FUN_08696478");
char *obj086966ec(void *p) __asm__("FUN_086955f4");
extern const char str086966ec[] __asm__("d_095be3fc");
struct T086966ec {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L086966ec *l() { return (L086966ec *)((char *)this + 12); }
    Rb a(int i) __asm__("FUN_086966ec");
};
Rb T086966ec::a(int i)
{
    if (i == -1) {
        if (m80 >= 0 && m80 < cnt086966ec(l()))
            return *(Rb *)obj086966ec(at086966ec(l(), m80));
    } else if (i >= 0 && i < cnt086966ec(l()))
        return *(Rb *)obj086966ec(at086966ec(l(), i));
    return Rb(str086966ec);
}
