/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L083d430cC1Eii=0x083e3d24 _ZN9L083d430cD1Ev=0x083e3d9c _ZN9L083d4350C1Eii=0x083e34b8 _ZN9L083d4350D1Ev=0x083e3538 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L083d430c {
    L083d430c(int a, int b);
    ~L083d430c();
    char m[184];
};
void g083d430c(void *q, L083d430c *l) __asm__("FUN_08083618");
void f083d430c(const int *p, void *q) __asm__("FUN_083d430c");
void f083d430c(const int *p, void *q)
{
    L083d430c l(p[0], p[1]);
    g083d430c(q, &l);
}

struct L083d4350 {
    L083d4350(int a, int b);
    ~L083d4350();
    char m[160];
};
void g083d4350(void *q, L083d4350 *l) __asm__("FUN_08083618");
void f083d4350(const int *p, void *q) __asm__("FUN_083d4350");
void f083d4350(const int *p, void *q)
{
    L083d4350 l(p[0], p[1]);
    g083d4350(q, &l);
}
