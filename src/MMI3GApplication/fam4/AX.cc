/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B086b8d3c { char b[-(-48) - 4]; };
int g1086b8d3c(char *) __asm__("FUN_086bd118");
void h1086b8d3c(B086b8d3c *, int, int) __asm__("FUN_086be548");
int h2086b8d3c(char *, int) __asm__("FUN_08077954");
int h3086b8d3c(char *, const unsigned &) __asm__("FUN_086b6e76");
int h10086b8d3c(int, int) __asm__("FUN_086b3a0a");
void h5086b8d3c(B086b8d3c *, int) __asm__("FUN_086be980");
void h6086b8d3c(B086b8d3c *) __asm__("FUN_086be5a4");
void f086b8d3c(char *self, int a, int b) __asm__("FUN_086b8d3c");
void f086b8d3c(char *self, int a, int b)
{
    int x = g1086b8d3c(self + 28);
    if (x) {
        B086b8d3c buf;
        h1086b8d3c(&buf, x, 0);
        h2086b8d3c(buf.b + 4, (int)(self + 32));
        h2086b8d3c((char *)h10086b8d3c(h3086b8d3c(buf.b + 4, 0xc0000009), b), a);
        h5086b8d3c(&buf, 0);
        h6086b8d3c(&buf);
    }
}

struct B086bc1f0 { char b[-(-48) - 4]; };
int g1086bc1f0(char *) __asm__("FUN_086bd118");
void h1086bc1f0(B086bc1f0 *, int, int) __asm__("FUN_086be548");
int h2086bc1f0(char *, int) __asm__("FUN_08077954");
int h3086bc1f0(char *, const unsigned &) __asm__("FUN_086bb16e");
int h10086bc1f0(int, int) __asm__("FUN_086b3a0a");
void h5086bc1f0(B086bc1f0 *, int) __asm__("FUN_086be980");
void h6086bc1f0(B086bc1f0 *) __asm__("FUN_086be5a4");
void f086bc1f0(char *self, int a, int b) __asm__("FUN_086bc1f0");
void f086bc1f0(char *self, int a, int b)
{
    int x = g1086bc1f0(self + 28);
    if (x) {
        B086bc1f0 buf;
        h1086bc1f0(&buf, x, 0);
        h2086bc1f0(buf.b + 4, (int)(self + 32));
        h2086bc1f0((char *)h10086bc1f0(h3086bc1f0(buf.b + 4, 0xc0000000), b), a);
        h5086bc1f0(&buf, 0);
        h6086bc1f0(&buf);
    }
}
