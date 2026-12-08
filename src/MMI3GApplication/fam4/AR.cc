/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B086b57ac { char b[-(-52) - 8]; };
int g1086b57ac(char *) __asm__("FUN_086bd118");
void h1086b57ac(B086b57ac *, int, int) __asm__("FUN_086be548");
int h2086b57ac(char *, char *) __asm__("FUN_08077954");
int h3086b57ac(char *, const unsigned &) __asm__("FUN_086b3a46");
int h4086b57ac(int, const short &) __asm__("FUN_0805e9ba");
void h5086b57ac(B086b57ac *, int) __asm__("FUN_086be980");
void h6086b57ac(B086b57ac *) __asm__("FUN_086be5a4");
void f086b57ac(char *self, short a) __asm__("FUN_086b57ac");
void f086b57ac(char *self, short a)
{
    int x = g1086b57ac(self + 28);
    if (x) {
        B086b57ac buf;
        h1086b57ac(&buf, x, 0);
        h2086b57ac(buf.b + 4, self + 32);
        h4086b57ac(h3086b57ac(buf.b + 4, 0x80000006), a);
        h5086b57ac(&buf, 0);
        h6086b57ac(&buf);
    }
}

struct B086b5948 { char b[-(-52) - 8]; };
int g1086b5948(char *) __asm__("FUN_086bd118");
void h1086b5948(B086b5948 *, int, int) __asm__("FUN_086be548");
int h2086b5948(char *, char *) __asm__("FUN_08077954");
int h3086b5948(char *, const unsigned &) __asm__("FUN_086b3a46");
int h4086b5948(int, const short &) __asm__("FUN_0805e9ba");
void h5086b5948(B086b5948 *, int) __asm__("FUN_086be980");
void h6086b5948(B086b5948 *) __asm__("FUN_086be5a4");
void f086b5948(char *self, short a) __asm__("FUN_086b5948");
void f086b5948(char *self, short a)
{
    int x = g1086b5948(self + 28);
    if (x) {
        B086b5948 buf;
        h1086b5948(&buf, x, 0);
        h2086b5948(buf.b + 4, self + 32);
        h4086b5948(h3086b5948(buf.b + 4, 0x80000009), a);
        h5086b5948(&buf, 0);
        h6086b5948(&buf);
    }
}

struct B086b694c { char b[-(-52) - 8]; };
int g1086b694c(char *) __asm__("FUN_086bd118");
void h1086b694c(B086b694c *, int, int) __asm__("FUN_086be548");
int h2086b694c(char *, char *) __asm__("FUN_08077954");
int h3086b694c(char *, const unsigned &) __asm__("FUN_086b60fa");
int h4086b694c(int, const short &) __asm__("FUN_0805e9ba");
void h5086b694c(B086b694c *, int) __asm__("FUN_086be980");
void h6086b694c(B086b694c *) __asm__("FUN_086be5a4");
void f086b694c(char *self, short a) __asm__("FUN_086b694c");
void f086b694c(char *self, short a)
{
    int x = g1086b694c(self + 28);
    if (x) {
        B086b694c buf;
        h1086b694c(&buf, x, 0);
        h2086b694c(buf.b + 4, self + 32);
        h4086b694c(h3086b694c(buf.b + 4, 0x80000001), a);
        h5086b694c(&buf, 0);
        h6086b694c(&buf);
    }
}
