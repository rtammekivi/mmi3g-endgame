/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1ERKS_=0x08609b84 */
struct Rb {
    Rb(const char *s);
    Rb(const Rb &p);
    ~Rb();
    int m;
};
struct L08694368;
int cnt08694368(L08694368 *l) __asm__("FUN_08692b28");
void *at08694368(L08694368 *l, int i) __asm__("FUN_086935f4");
char *obj08694368(void *p) __asm__("FUN_0869281c");
int cnt208694368(char *l) __asm__("FUN_08692ab4");
void *at208694368(char *l, int i) __asm__("FUN_086939fc");
char *obj208694368(void *p) __asm__("FUN_08692858");
extern const char str08694368[] __asm__("d_095be304");
struct T08694368 {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L08694368 *l() { return (L08694368 *)((char *)this + 12); }
    Rb a(int j, int i) __asm__("FUN_08694368");
};
Rb T08694368::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m80;
    if (i < cnt08694368(l())) {
        if (j < cnt208694368(obj08694368(at08694368(l(), i)) + 56))
            return *(Rb *)(obj208694368(at208694368(obj08694368(at08694368(l(), i)) + 56, j)));
    }
    return Rb(str08694368);
}

struct L0869714c;
int cnt0869714c(L0869714c *l) __asm__("FUN_08695900");
void *at0869714c(L0869714c *l, int i) __asm__("FUN_086963cc");
char *obj0869714c(void *p) __asm__("FUN_086955f4");
int cnt20869714c(char *l) __asm__("FUN_0869588c");
void *at20869714c(char *l, int i) __asm__("FUN_086967d4");
char *obj20869714c(void *p) __asm__("FUN_08695630");
extern const char str0869714c[] __asm__("d_095be3fc");
struct T0869714c {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L0869714c *l() { return (L0869714c *)((char *)this + 12); }
    Rb a(int j, int i) __asm__("FUN_0869714c");
};
Rb T0869714c::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m80;
    if (i < cnt0869714c(l())) {
        if (j < cnt20869714c(obj0869714c(at0869714c(l(), i)) + 56))
            return *(Rb *)(obj20869714c(at20869714c(obj0869714c(at0869714c(l(), i)) + 56, j)));
    }
    return Rb(str0869714c);
}
