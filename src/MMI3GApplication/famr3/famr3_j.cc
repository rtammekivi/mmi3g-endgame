/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868e8cc;
int cnt0868e8cc(L0868e8cc *l) __asm__("FUN_0868da54");
void *at0868e8cc(L0868e8cc *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e8cc(void *p) __asm__("FUN_0868d898");
int cnt20868e8cc(char *l) __asm__("FUN_0868da30");
void *at20868e8cc(char *l, int i) __asm__("FUN_0868e448");
char *obj20868e8cc(void *p) __asm__("FUN_0868d8c4");
struct T0868e8cc {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e8cc *l() { return (L0868e8cc *)((char *)this + 16); }
    unsigned char a(int j, int i) __asm__("FUN_0868e8cc");
};
unsigned char T0868e8cc::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e8cc(l())) {
        if (j < cnt20868e8cc(obj0868e8cc(at0868e8cc(l(), i)) + 48))
            return *(unsigned char *)(obj20868e8cc(at20868e8cc(obj0868e8cc(at0868e8cc(l(), i)) + 48, j)) + 12);
    }
    return 0xff;
}

struct L086903e0;
int cnt086903e0(L086903e0 *l) __asm__("FUN_0868f558");
void *at086903e0(L086903e0 *l, int i) __asm__("FUN_0868fbfc");
char *obj086903e0(void *p) __asm__("FUN_0868f39c");
int cnt2086903e0(char *l) __asm__("FUN_0868f534");
void *at2086903e0(char *l, int i) __asm__("FUN_0868ff4c");
char *obj2086903e0(void *p) __asm__("FUN_0868f3c8");
struct T086903e0 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L086903e0 *l() { return (L086903e0 *)((char *)this + 16); }
    unsigned char a(int j, int i) __asm__("FUN_086903e0");
};
unsigned char T086903e0::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt086903e0(l())) {
        if (j < cnt2086903e0(obj086903e0(at086903e0(l(), i)) + 48))
            return *(unsigned char *)(obj2086903e0(at2086903e0(obj086903e0(at086903e0(l(), i)) + 48, j)) + 12);
    }
    return 0xff;
}
