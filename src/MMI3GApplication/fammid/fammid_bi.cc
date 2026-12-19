/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L08400b5cC1EiRK9P08400b5c=0x083ffba0 _ZN9L08400b5cD1Ev=0x083ffdf0 _ZN9L08400ba4C1EiRK9P08400ba4=0x083ffba0 _ZN9L08400ba4D1Ev=0x083ffdf0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P08400b5c {
    int a, b;
};
struct L08400b5c {
    L08400b5c(int k, const P08400b5c &p);
    ~L08400b5c();
    char m[112];
};
void g08400b5c(void *self, L08400b5c *l) __asm__("FUN_083fffd8");
void f08400b5c(void *self) __asm__("FUN_08400b5c");
void f08400b5c(void *self)
{
    P08400b5c p = { 0, 0 };
    L08400b5c l(1001, p);
    g08400b5c(self, &l);
}

struct P08400ba4 {
    int a, b;
};
struct L08400ba4 {
    L08400ba4(int k, const P08400ba4 &p);
    ~L08400ba4();
    char m[112];
};
void g08400ba4(void *self, L08400ba4 *l) __asm__("FUN_083fffd8");
void f08400ba4(void *self) __asm__("FUN_08400ba4");
void f08400ba4(void *self)
{
    P08400ba4 p = { 0, 0 };
    L08400ba4 l(1000, p);
    g08400ba4(self, &l);
}
