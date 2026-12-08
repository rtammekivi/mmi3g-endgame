/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R0865f8f0C1Ei=0x08609b84 _ZN9R0865f8f0C1EPKc=0x08609af8 _ZN9R0865fbe4C1Ei=0x08609b84 _ZN9R0865fbe4C1EPKc=0x08609af8 _ZN9R0865fc6cC1Ei=0x08609b84 _ZN9R0865fc6cC1EPKc=0x08609af8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R0865f8f0 {
    R0865f8f0(int);
    R0865f8f0(const char *);
    ~R0865f8f0();
    int m_[3];
};
int s10865f8f0(char *, int *) __asm__("FUN_0865f88c");
int s20865f8f0(char *, int) __asm__("FUN_0865c818");
extern const char str0865f8f0[] __asm__("d_095b3268");
R0865f8f0 f0865f8f0(char *self, int a) __asm__("FUN_0865f8f0");
R0865f8f0 f0865f8f0(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 184;
    int i = s10865f8f0(s, &a);
    if (i != -1)
        return R0865f8f0(s20865f8f0(s, i));
    return R0865f8f0(str0865f8f0);
}

struct R0865fbe4 {
    R0865fbe4(int);
    R0865fbe4(const char *);
    ~R0865fbe4();
    int m_[3];
};
int s10865fbe4(char *, int *) __asm__("FUN_0865f88c");
int s20865fbe4(char *, int) __asm__("FUN_0865c818");
extern const char str0865fbe4[] __asm__("d_095b3268");
R0865fbe4 f0865fbe4(char *self, int a) __asm__("FUN_0865fbe4");
R0865fbe4 f0865fbe4(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 256;
    int i = s10865fbe4(s, &a);
    if (i != -1)
        return R0865fbe4(s20865fbe4(s, i));
    return R0865fbe4(str0865fbe4);
}

struct R0865fc6c {
    R0865fc6c(int);
    R0865fc6c(const char *);
    ~R0865fc6c();
    int m_[3];
};
int s10865fc6c(char *, int *) __asm__("FUN_0865f88c");
int s20865fc6c(char *, int) __asm__("FUN_0865c818");
extern const char str0865fc6c[] __asm__("d_095b3268");
R0865fc6c f0865fc6c(char *self, int a) __asm__("FUN_0865fc6c");
R0865fc6c f0865fc6c(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 220;
    int i = s10865fc6c(s, &a);
    if (i != -1)
        return R0865fc6c(s20865fc6c(s, i));
    return R0865fc6c(str0865fc6c);
}
