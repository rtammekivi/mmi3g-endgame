/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868e5b4;
int cnt0868e5b4(L0868e5b4 *l) __asm__("FUN_0868da54");
void *at0868e5b4(L0868e5b4 *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e5b4(void *p) __asm__("FUN_0868d898");
int cnt20868e5b4(char *l) __asm__("FUN_0868da30");
void *at20868e5b4(char *l, int i) __asm__("FUN_0868e448");
char *obj20868e5b4(void *p) __asm__("FUN_0868d8c4");
struct T0868e5b4 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e5b4 *l() { return (L0868e5b4 *)((char *)this + 16); }
    int a() __asm__("FUN_0868e5b4");
};
int T0868e5b4::a()
{
    if (m44 < cnt0868e5b4(l())) {
        if (m4 < cnt20868e5b4(obj0868e5b4(at0868e5b4(l(), m44)) + 48))
            return *(int *)(obj20868e5b4(at20868e5b4(obj0868e5b4(at0868e5b4(l(), m44)) + 48, m4)) + 36);
    }
    return 255;
}

struct L0868e7a0;
int cnt0868e7a0(L0868e7a0 *l) __asm__("FUN_0868da54");
void *at0868e7a0(L0868e7a0 *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e7a0(void *p) __asm__("FUN_0868d898");
int cnt20868e7a0(char *l) __asm__("FUN_0868da30");
void *at20868e7a0(char *l, int i) __asm__("FUN_0868e448");
char *obj20868e7a0(void *p) __asm__("FUN_0868d8c4");
struct T0868e7a0 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e7a0 *l() { return (L0868e7a0 *)((char *)this + 16); }
    int a() __asm__("FUN_0868e7a0");
};
int T0868e7a0::a()
{
    if (m44 < cnt0868e7a0(l())) {
        if (m4 < cnt20868e7a0(obj0868e7a0(at0868e7a0(l(), m44)) + 48))
            return *(int *)(obj20868e7a0(at20868e7a0(obj0868e7a0(at0868e7a0(l(), m44)) + 48, m4)) + 40);
    }
    return 255;
}

struct L086900c0;
int cnt086900c0(L086900c0 *l) __asm__("FUN_0868f558");
void *at086900c0(L086900c0 *l, int i) __asm__("FUN_0868fbfc");
char *obj086900c0(void *p) __asm__("FUN_0868f39c");
int cnt2086900c0(char *l) __asm__("FUN_0868f534");
void *at2086900c0(char *l, int i) __asm__("FUN_0868ff4c");
char *obj2086900c0(void *p) __asm__("FUN_0868f3c8");
struct T086900c0 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L086900c0 *l() { return (L086900c0 *)((char *)this + 16); }
    int a() __asm__("FUN_086900c0");
};
int T086900c0::a()
{
    if (m44 < cnt086900c0(l())) {
        if (m4 < cnt2086900c0(obj086900c0(at086900c0(l(), m44)) + 48))
            return *(int *)(obj2086900c0(at2086900c0(obj086900c0(at086900c0(l(), m44)) + 48, m4)) + 28);
    }
    return 255;
}

struct L086902b4;
int cnt086902b4(L086902b4 *l) __asm__("FUN_0868f558");
void *at086902b4(L086902b4 *l, int i) __asm__("FUN_0868fbfc");
char *obj086902b4(void *p) __asm__("FUN_0868f39c");
int cnt2086902b4(char *l) __asm__("FUN_0868f534");
void *at2086902b4(char *l, int i) __asm__("FUN_0868ff4c");
char *obj2086902b4(void *p) __asm__("FUN_0868f3c8");
struct T086902b4 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L086902b4 *l() { return (L086902b4 *)((char *)this + 16); }
    int a() __asm__("FUN_086902b4");
};
int T086902b4::a()
{
    if (m44 < cnt086902b4(l())) {
        if (m4 < cnt2086902b4(obj086902b4(at086902b4(l(), m44)) + 48))
            return *(int *)(obj2086902b4(at2086902b4(obj086902b4(at086902b4(l(), m44)) + 48, m4)) + 32);
    }
    return 255;
}
