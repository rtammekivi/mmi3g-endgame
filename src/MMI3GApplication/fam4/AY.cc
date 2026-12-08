/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B086b6aa0 { char b[44]; };
struct T086b6aa0 { char b[16]; };
struct U086b6aa0 { char b[-(-80) - 64]; };
int g1086b6aa0(char *) __asm__("FUN_086bd118");
void h1086b6aa0(B086b6aa0 *, int, int) __asm__("FUN_086be548");
int h2086b6aa0(char *, char *) __asm__("FUN_08077954");
int h3086b6aa0(char *, const unsigned &) __asm__("FUN_086b60fa");
void h20086b6aa0(T086b6aa0 *, int) __asm__("FUN_0831b288");
int h21086b6aa0(T086b6aa0 *, int) __asm__("FUN_0832de64");
void h7086b6aa0(U086b6aa0 *, int) __asm__("FUN_0806c508");
int h8086b6aa0(U086b6aa0 *, int) __asm__("FUN_0806c720");
void h9086b6aa0(U086b6aa0 *) __asm__("FUN_0804d4b0");
void h22086b6aa0(T086b6aa0 *) __asm__("FUN_080728e0");
void h5086b6aa0(B086b6aa0 *, int) __asm__("FUN_086be980");
void h6086b6aa0(B086b6aa0 *) __asm__("FUN_086be5a4");
void f086b6aa0(char *self, int a, int b) __asm__("FUN_086b6aa0");
void f086b6aa0(char *self, int a, int b)
{
    int x = g1086b6aa0(self + 28);
    if (x) {
        B086b6aa0 buf;
        h1086b6aa0(&buf, x, 0);
        h2086b6aa0(buf.b + 4, self + 32);
        int r = h3086b6aa0(buf.b + 4, 0x80000003);
        T086b6aa0 t;
        h20086b6aa0(&t, a);
        int r2 = h21086b6aa0(&t, r);
        U086b6aa0 u;
        h7086b6aa0(&u, b);
        h8086b6aa0(&u, r2);
        h9086b6aa0(&u);
        h22086b6aa0(&t);
        h5086b6aa0(&buf, 0);
        h6086b6aa0(&buf);
    }
}

struct B086b6c9c { char b[44]; };
struct T086b6c9c { char b[16]; };
struct U086b6c9c { char b[-(-80) - 64]; };
int g1086b6c9c(char *) __asm__("FUN_086bd118");
void h1086b6c9c(B086b6c9c *, int, int) __asm__("FUN_086be548");
int h2086b6c9c(char *, char *) __asm__("FUN_08077954");
int h3086b6c9c(char *, const unsigned &) __asm__("FUN_086b60fa");
void h20086b6c9c(T086b6c9c *, int) __asm__("FUN_0806c508");
int h21086b6c9c(T086b6c9c *, int) __asm__("FUN_0806c720");
void h7086b6c9c(U086b6c9c *, int) __asm__("FUN_0831b288");
int h8086b6c9c(U086b6c9c *, int) __asm__("FUN_0832de64");
void h9086b6c9c(U086b6c9c *) __asm__("FUN_080728e0");
void h22086b6c9c(T086b6c9c *) __asm__("FUN_0804d4b0");
void h5086b6c9c(B086b6c9c *, int) __asm__("FUN_086be980");
void h6086b6c9c(B086b6c9c *) __asm__("FUN_086be5a4");
void f086b6c9c(char *self, int a, int b) __asm__("FUN_086b6c9c");
void f086b6c9c(char *self, int a, int b)
{
    int x = g1086b6c9c(self + 28);
    if (x) {
        B086b6c9c buf;
        h1086b6c9c(&buf, x, 0);
        h2086b6c9c(buf.b + 4, self + 32);
        int r = h3086b6c9c(buf.b + 4, 0x80000000);
        T086b6c9c t;
        h20086b6c9c(&t, a);
        int r2 = h21086b6c9c(&t, r);
        U086b6c9c u;
        h7086b6c9c(&u, b);
        h8086b6c9c(&u, r2);
        h9086b6c9c(&u);
        h22086b6c9c(&t);
        h5086b6c9c(&buf, 0);
        h6086b6c9c(&buf);
    }
}

struct B086bc710 { char b[44]; };
struct T086bc710 { char b[16]; };
struct U086bc710 { char b[-(-80) - 64]; };
int g1086bc710(char *) __asm__("FUN_086bd118");
void h1086bc710(B086bc710 *, int, int) __asm__("FUN_086be548");
int h2086bc710(char *, char *) __asm__("FUN_08077954");
int h3086bc710(char *, const unsigned &) __asm__("FUN_086bb16e");
void h20086bc710(T086bc710 *, int) __asm__("FUN_0806c508");
int h21086bc710(T086bc710 *, int) __asm__("FUN_0806c720");
void h7086bc710(U086bc710 *, int) __asm__("FUN_0831b288");
int h8086bc710(U086bc710 *, int) __asm__("FUN_0832de64");
void h9086bc710(U086bc710 *) __asm__("FUN_080728e0");
void h22086bc710(T086bc710 *) __asm__("FUN_0804d4b0");
void h5086bc710(B086bc710 *, int) __asm__("FUN_086be980");
void h6086bc710(B086bc710 *) __asm__("FUN_086be5a4");
void f086bc710(char *self, int a, int b) __asm__("FUN_086bc710");
void f086bc710(char *self, int a, int b)
{
    int x = g1086bc710(self + 28);
    if (x) {
        B086bc710 buf;
        h1086bc710(&buf, x, 0);
        h2086bc710(buf.b + 4, self + 32);
        int r = h3086bc710(buf.b + 4, 0x80000000);
        T086bc710 t;
        h20086bc710(&t, a);
        int r2 = h21086bc710(&t, r);
        U086bc710 u;
        h7086bc710(&u, b);
        h8086bc710(&u, r2);
        h9086bc710(&u);
        h22086bc710(&t);
        h5086bc710(&buf, 0);
        h6086bc710(&buf);
    }
}

struct B086bc7e4 { char b[44]; };
struct T086bc7e4 { char b[16]; };
struct U086bc7e4 { char b[-(-80) - 64]; };
int g1086bc7e4(char *) __asm__("FUN_086bd118");
void h1086bc7e4(B086bc7e4 *, int, int) __asm__("FUN_086be548");
int h2086bc7e4(char *, char *) __asm__("FUN_08077954");
int h3086bc7e4(char *, const unsigned &) __asm__("FUN_086bb16e");
void h20086bc7e4(T086bc7e4 *, int) __asm__("FUN_0831b288");
int h21086bc7e4(T086bc7e4 *, int) __asm__("FUN_0832de64");
void h7086bc7e4(U086bc7e4 *, int) __asm__("FUN_08085a24");
int h8086bc7e4(U086bc7e4 *, int) __asm__("FUN_0808c4d8");
void h9086bc7e4(U086bc7e4 *) __asm__("FUN_0808588c");
void h22086bc7e4(T086bc7e4 *) __asm__("FUN_080728e0");
void h5086bc7e4(B086bc7e4 *, int) __asm__("FUN_086be980");
void h6086bc7e4(B086bc7e4 *) __asm__("FUN_086be5a4");
void f086bc7e4(char *self, int a, int b) __asm__("FUN_086bc7e4");
void f086bc7e4(char *self, int a, int b)
{
    int x = g1086bc7e4(self + 28);
    if (x) {
        B086bc7e4 buf;
        h1086bc7e4(&buf, x, 0);
        h2086bc7e4(buf.b + 4, self + 32);
        int r = h3086bc7e4(buf.b + 4, 0x8000000a);
        T086bc7e4 t;
        h20086bc7e4(&t, a);
        int r2 = h21086bc7e4(&t, r);
        U086bc7e4 u;
        h7086bc7e4(&u, b);
        h8086bc7e4(&u, r2);
        h9086bc7e4(&u);
        h22086bc7e4(&t);
        h5086bc7e4(&buf, 0);
        h6086bc7e4(&buf);
    }
}
