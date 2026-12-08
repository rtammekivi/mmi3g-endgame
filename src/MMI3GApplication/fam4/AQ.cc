/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B086b5838 { char b[-(-48) - 4]; };
int g1086b5838(char *) __asm__("FUN_086bd118");
void h1086b5838(B086b5838 *, int, int) __asm__("FUN_086be548");
int h2086b5838(char *, char *) __asm__("FUN_08077954");
int h3086b5838(char *, const unsigned &) __asm__("FUN_086b3a46");
void h5086b5838(B086b5838 *, int) __asm__("FUN_086be980");
void h6086b5838(B086b5838 *) __asm__("FUN_086be5a4");
void f086b5838(char *self, char *a) __asm__("FUN_086b5838");
void f086b5838(char *self, char *a)
{
    int x = g1086b5838(self + 28);
    if (x) {
        B086b5838 buf;
        h1086b5838(&buf, x, 0);
        h2086b5838(buf.b + 4, self + 32);
        h2086b5838((char *)h3086b5838(buf.b + 4, 0x80000007), a);
        h5086b5838(&buf, 0);
        h6086b5838(&buf);
    }
}

struct B086b59d4 { char b[-(-48) - 4]; };
int g1086b59d4(char *) __asm__("FUN_086bd118");
void h1086b59d4(B086b59d4 *, int, int) __asm__("FUN_086be548");
int h2086b59d4(char *, char *) __asm__("FUN_08077954");
int h3086b59d4(char *, const unsigned &) __asm__("FUN_086b3a46");
void h5086b59d4(B086b59d4 *, int) __asm__("FUN_086be980");
void h6086b59d4(B086b59d4 *) __asm__("FUN_086be5a4");
void f086b59d4(char *self, char *a) __asm__("FUN_086b59d4");
void f086b59d4(char *self, char *a)
{
    int x = g1086b59d4(self + 28);
    if (x) {
        B086b59d4 buf;
        h1086b59d4(&buf, x, 0);
        h2086b59d4(buf.b + 4, self + 32);
        h2086b59d4((char *)h3086b59d4(buf.b + 4, 0x8000000a), a);
        h5086b59d4(&buf, 0);
        h6086b59d4(&buf);
    }
}

struct B086b8f0c { char b[-(-48) - 4]; };
int g1086b8f0c(char *) __asm__("FUN_086bd118");
void h1086b8f0c(B086b8f0c *, int, int) __asm__("FUN_086be548");
int h2086b8f0c(char *, char *) __asm__("FUN_08077954");
int h3086b8f0c(char *, const unsigned &) __asm__("FUN_086b6e76");
void h5086b8f0c(B086b8f0c *, int) __asm__("FUN_086be980");
void h6086b8f0c(B086b8f0c *) __asm__("FUN_086be5a4");
void f086b8f0c(char *self, char *a) __asm__("FUN_086b8f0c");
void f086b8f0c(char *self, char *a)
{
    int x = g1086b8f0c(self + 28);
    if (x) {
        B086b8f0c buf;
        h1086b8f0c(&buf, x, 0);
        h2086b8f0c(buf.b + 4, self + 32);
        h2086b8f0c((char *)h3086b8f0c(buf.b + 4, 0x80000009), a);
        h5086b8f0c(&buf, 0);
        h6086b8f0c(&buf);
    }
}
