/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R0865f978C1Ei=0x08609b84 _ZN9R0865f9e4C1Ei=0x08609b84 _ZN9R0865fa50C1Ei=0x08609b84 _ZN9R0865fb78C1Ei=0x08609b84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R0865f978 {
    R0865f978(int);
    ~R0865f978();
    int m_;
};
int s10865f978(char *, int *) __asm__("FUN_0865f88c");
int s20865f978(char *, int) __asm__("FUN_0865c818");
R0865f978 f0865f978(char *self, int a) __asm__("FUN_0865f978");
R0865f978 f0865f978(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1332;
    return R0865f978(s20865f978(s, s10865f978(s, &a)));
}

struct R0865f9e4 {
    R0865f9e4(int);
    ~R0865f9e4();
    int m_;
};
int s10865f9e4(char *, int *) __asm__("FUN_0865f88c");
int s20865f9e4(char *, int) __asm__("FUN_0865c818");
R0865f9e4 f0865f9e4(char *self, int a) __asm__("FUN_0865f9e4");
R0865f9e4 f0865f9e4(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1212;
    return R0865f9e4(s20865f9e4(s, s10865f9e4(s, &a)));
}

struct R0865fa50 {
    R0865fa50(int);
    ~R0865fa50();
    int m_;
};
int s10865fa50(char *, int *) __asm__("FUN_0865f88c");
int s20865fa50(char *, int) __asm__("FUN_0865c818");
R0865fa50 f0865fa50(char *self, int a) __asm__("FUN_0865fa50");
R0865fa50 f0865fa50(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 864;
    return R0865fa50(s20865fa50(s, s10865fa50(s, &a)));
}

struct R0865fb78 {
    R0865fb78(int);
    ~R0865fb78();
    int m_;
};
int s10865fb78(char *, int *) __asm__("FUN_0865f88c");
int s20865fb78(char *, int) __asm__("FUN_0865c818");
R0865fb78 f0865fb78(char *self, int a) __asm__("FUN_0865fb78");
R0865fb78 f0865fb78(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 612;
    return R0865fb78(s20865fb78(s, s10865fb78(s, &a)));
}
