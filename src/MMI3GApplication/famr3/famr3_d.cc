/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868e164;
int cnt0868e164(L0868e164 *l) __asm__("FUN_0868da54");
void *at0868e164(L0868e164 *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e164(void *p) __asm__("FUN_0868d898");
int cnt20868e164(char *l) __asm__("FUN_0868da30");
struct T0868e164 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e164 *l() { return (L0868e164 *)((char *)this + 16); }
    unsigned char a(int i) __asm__("FUN_0868e164");
};
unsigned char T0868e164::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e164(l()))
        return cnt20868e164(obj0868e164(at0868e164(l(), i)) + 48);
    return 0;
}

struct L0868fc68;
int cnt0868fc68(L0868fc68 *l) __asm__("FUN_0868f558");
void *at0868fc68(L0868fc68 *l, int i) __asm__("FUN_0868fbfc");
char *obj0868fc68(void *p) __asm__("FUN_0868f39c");
int cnt20868fc68(char *l) __asm__("FUN_0868f534");
struct T0868fc68 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868fc68 *l() { return (L0868fc68 *)((char *)this + 16); }
    unsigned char a(int i) __asm__("FUN_0868fc68");
};
unsigned char T0868fc68::a(int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868fc68(l()))
        return cnt20868fc68(obj0868fc68(at0868fc68(l(), i)) + 48);
    return 0;
}
