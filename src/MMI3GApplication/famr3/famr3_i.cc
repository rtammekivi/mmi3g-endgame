/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868e838;
int cnt0868e838(L0868e838 *l) __asm__("FUN_0868da54");
void *at0868e838(L0868e838 *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e838(void *p) __asm__("FUN_0868d898");
int cnt20868e838(char *l) __asm__("FUN_0868da30");
void *at20868e838(char *l, int i) __asm__("FUN_0868e448");
char *obj20868e838(void *p) __asm__("FUN_0868d8c4");
struct T0868e838 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e838 *l() { return (L0868e838 *)((char *)this + 16); }
    int a(int j, int i) __asm__("FUN_0868e838");
};
int T0868e838::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0868e838(l())) {
        if (j < cnt20868e838(obj0868e838(at0868e838(l(), i)) + 48))
            return *(int *)(obj20868e838(at20868e838(obj0868e838(at0868e838(l(), i)) + 48, j)) + 16);
    }
    return 0xff;
}

struct L0869034c;
int cnt0869034c(L0869034c *l) __asm__("FUN_0868f558");
void *at0869034c(L0869034c *l, int i) __asm__("FUN_0868fbfc");
char *obj0869034c(void *p) __asm__("FUN_0868f39c");
int cnt20869034c(char *l) __asm__("FUN_0868f534");
void *at20869034c(char *l, int i) __asm__("FUN_0868ff4c");
char *obj20869034c(void *p) __asm__("FUN_0868f3c8");
struct T0869034c {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0869034c *l() { return (L0869034c *)((char *)this + 16); }
    int a(int j, int i) __asm__("FUN_0869034c");
};
int T0869034c::a(int j, int i)
{
    if (i == -1)
        i = (signed char)m44;
    if (i < cnt0869034c(l())) {
        if (j < cnt20869034c(obj0869034c(at0869034c(l(), i)) + 48))
            return *(int *)(obj20869034c(at20869034c(obj0869034c(at0869034c(l(), i)) + 48, j)) + 16);
    }
    return 0xff;
}
