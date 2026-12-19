/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L08327484C1Ei=0x08327244 _ZN9L08327484D1Ev=0x08327254 _ZN9L08327d68C1Ei=0x08327a88 _ZN9L08327d68D1Ev=0x08327a98 _ZN9L083288c0C1Ei=0x083286bc _ZN9L083288c0D1Ev=0x083275a2 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L08327484 {
    L08327484(int v);
    ~L08327484();
    int v;
};
void base08327484(char *self) __asm__("FUN_083272d8");
void inc08327484(char *p) __asm__("FUN_083272b4");
extern int g08327484 __asm__("d_09cd8c58");
void f08327484(char *self, int b) __asm__("FUN_08327484");
void f08327484(char *self, int b)
{
    base08327484(self);
    *(int *)self = 0x94893f8;
    if (!b) {
        char *m = self + 4;
        {
            L08327484 l(g08327484);
            *(int *)(self + 4) = l.v;
        }
        inc08327484(m);
    }
}

struct L08327d68 {
    L08327d68(int v);
    ~L08327d68();
    int v;
};
void base08327d68(char *self) __asm__("FUN_08327b8c");
void inc08327d68(char *p) __asm__("FUN_08327b68");
extern int g08327d68 __asm__("d_09cd8c5c");
void f08327d68(char *self, int b) __asm__("FUN_08327d68");
void f08327d68(char *self, int b)
{
    base08327d68(self);
    *(int *)self = 0x948945c;
    if (!b) {
        char *m = self + 4;
        {
            L08327d68 l(g08327d68);
            *(int *)(self + 4) = l.v;
        }
        inc08327d68(m);
    }
}

struct L083288c0 {
    L083288c0(int v);
    ~L083288c0();
    int v;
};
void base083288c0(char *self) __asm__("FUN_08328704");
void inc083288c0(char *p) __asm__("FUN_0831cec8");
extern int g083288c0 __asm__("d_09cd8c60");
void f083288c0(char *self, int b) __asm__("FUN_083288c0");
void f083288c0(char *self, int b)
{
    base083288c0(self);
    *(int *)self = 0x94894b8;
    if (!b) {
        char *m = self + 4;
        {
            L083288c0 l(g083288c0);
            *(int *)(self + 4) = l.v;
        }
        inc083288c0(m);
    }
}
