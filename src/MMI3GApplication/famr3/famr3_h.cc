/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868ff70;
int cnt0868ff70(L0868ff70 *l) __asm__("FUN_0868f558");
void *at0868ff70(L0868ff70 *l, int i) __asm__("FUN_0868fbfc");
char *obj0868ff70(void *p) __asm__("FUN_0868f39c");
int cnt20868ff70(char *l) __asm__("FUN_0868f534");
void *at20868ff70(char *l, int i) __asm__("FUN_0868ff4c");
char *obj20868ff70(void *p) __asm__("FUN_0868f3c8");
struct T0868ff70 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868ff70 *l() { return (L0868ff70 *)((char *)this + 16); }
    int a() __asm__("FUN_0868ff70");
};
int T0868ff70::a()
{
    if (m44 < cnt0868ff70(l())) {
        if (m4 < cnt20868ff70(obj0868ff70(at0868ff70(l(), m44)) + 48))
            return *(short *)(obj20868ff70(at20868ff70(obj0868ff70(at0868ff70(l(), m44)) + 48, m4)) + 24);
    }
    return 65536;
}

struct L08690018;
int cnt08690018(L08690018 *l) __asm__("FUN_0868f558");
void *at08690018(L08690018 *l, int i) __asm__("FUN_0868fbfc");
char *obj08690018(void *p) __asm__("FUN_0868f39c");
int cnt208690018(char *l) __asm__("FUN_0868f534");
void *at208690018(char *l, int i) __asm__("FUN_0868ff4c");
char *obj208690018(void *p) __asm__("FUN_0868f3c8");
struct T08690018 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L08690018 *l() { return (L08690018 *)((char *)this + 16); }
    int a() __asm__("FUN_08690018");
};
int T08690018::a()
{
    if (m44 < cnt08690018(l())) {
        if (m4 < cnt208690018(obj08690018(at08690018(l(), m44)) + 48))
            return *(short *)(obj208690018(at208690018(obj08690018(at08690018(l(), m44)) + 48, m4)) + 20);
    }
    return 65536;
}

struct L08690164;
int cnt08690164(L08690164 *l) __asm__("FUN_0868f558");
void *at08690164(L08690164 *l, int i) __asm__("FUN_0868fbfc");
char *obj08690164(void *p) __asm__("FUN_0868f39c");
int cnt208690164(char *l) __asm__("FUN_0868f534");
void *at208690164(char *l, int i) __asm__("FUN_0868ff4c");
char *obj208690164(void *p) __asm__("FUN_0868f3c8");
struct T08690164 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L08690164 *l() { return (L08690164 *)((char *)this + 16); }
    int a() __asm__("FUN_08690164");
};
int T08690164::a()
{
    if (m44 < cnt08690164(l())) {
        if (m4 < cnt208690164(obj08690164(at08690164(l(), m44)) + 48))
            return *(short *)(obj208690164(at208690164(obj08690164(at08690164(l(), m44)) + 48, m4)) + 26);
    }
    return 65536;
}

struct L0869020c;
int cnt0869020c(L0869020c *l) __asm__("FUN_0868f558");
void *at0869020c(L0869020c *l, int i) __asm__("FUN_0868fbfc");
char *obj0869020c(void *p) __asm__("FUN_0868f39c");
int cnt20869020c(char *l) __asm__("FUN_0868f534");
void *at20869020c(char *l, int i) __asm__("FUN_0868ff4c");
char *obj20869020c(void *p) __asm__("FUN_0868f3c8");
struct T0869020c {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0869020c *l() { return (L0869020c *)((char *)this + 16); }
    int a() __asm__("FUN_0869020c");
};
int T0869020c::a()
{
    if (m44 < cnt0869020c(l())) {
        if (m4 < cnt20869020c(obj0869020c(at0869020c(l(), m44)) + 48))
            return *(short *)(obj20869020c(at20869020c(obj0869020c(at0869020c(l(), m44)) + 48, m4)) + 22);
    }
    return 65536;
}
