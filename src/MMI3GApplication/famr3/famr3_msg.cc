/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S;
struct P;
void *find086b5a5c(void *p) __asm__("FUN_086bd118");
void mk086b5a5c(void *m, void *x, int k) __asm__("FUN_086be548");
S &put086b5a5c(void *s, void *v) __asm__("FUN_08077954");
S &putk086b5a5c(void *s, const int &k) __asm__("FUN_086b3a46");
void oc086b5a5c(void *o, const P &p) __asm__("FUN_0806c508");
S &wr086b5a5c(void *o, S &s) __asm__("FUN_0806c720");
S &putc086b5a5c(S &s, const unsigned char &v) __asm__("FUN_0805e97e");
void od086b5a5c(void *o) __asm__("FUN_0804d4b0");
void send086b5a5c(void *m, int k) __asm__("FUN_086be980");
void fin086b5a5c(void *m) __asm__("FUN_086be5a4");
void f086b5a5c(char *self, const P &p, unsigned char b, unsigned char c) __asm__("FUN_086b5a5c");
void f086b5a5c(char *self, const P &p, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    void *x = find086b5a5c(self + 28);
    if (x) {
        char m[44];
        mk086b5a5c(m, x, 0);
        put086b5a5c(m + 4, self + 32);
        int k = (int)0x80000004;
        S &s = putk086b5a5c(m + 4, k);
        char o[16];
        oc086b5a5c(o, p);
        putc086b5a5c(putc086b5a5c(wr086b5a5c(o, s), v[0]), v[1]);
        od086b5a5c(o);
        send086b5a5c(m, 0);
        fin086b5a5c(m);
    }
}

void *find086b5f2c(void *p) __asm__("FUN_086bd118");
void mk086b5f2c(void *m, void *x, int k) __asm__("FUN_086be548");
S &put086b5f2c(void *s, void *v) __asm__("FUN_08077954");
S &putk086b5f2c(void *s, const int &k) __asm__("FUN_086b3a46");
void oc086b5f2c(void *o, const P &p) __asm__("FUN_080bbb08");
S &wr086b5f2c(void *o, S &s) __asm__("FUN_080ec7f4");
S &putc086b5f2c(S &s, const unsigned char &v) __asm__("FUN_0805e97e");
void od086b5f2c(void *o) __asm__("FUN_0804d504");
void send086b5f2c(void *m, int k) __asm__("FUN_086be980");
void fin086b5f2c(void *m) __asm__("FUN_086be5a4");
void f086b5f2c(char *self, const P &p, unsigned char b, unsigned char c) __asm__("FUN_086b5f2c");
void f086b5f2c(char *self, const P &p, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    void *x = find086b5f2c(self + 28);
    if (x) {
        char m[44];
        mk086b5f2c(m, x, 0);
        put086b5f2c(m + 4, self + 32);
        int k = (int)0x80000003;
        S &s = putk086b5f2c(m + 4, k);
        char o[16];
        oc086b5f2c(o, p);
        putc086b5f2c(putc086b5f2c(wr086b5f2c(o, s), v[0]), v[1]);
        od086b5f2c(o);
        send086b5f2c(m, 0);
        fin086b5f2c(m);
    }
}

void *find086bc5a4(void *p) __asm__("FUN_086bd118");
void mk086bc5a4(void *m, void *x, int k) __asm__("FUN_086be548");
S &put086bc5a4(void *s, void *v) __asm__("FUN_08077954");
S &putk086bc5a4(void *s, const int &k) __asm__("FUN_086bb16e");
void oc086bc5a4(void *o, const P &p) __asm__("FUN_0806c508");
S &wr086bc5a4(void *o, S &s) __asm__("FUN_0806c720");
S &putc086bc5a4(S &s, const unsigned char &v) __asm__("FUN_0805e97e");
void od086bc5a4(void *o) __asm__("FUN_0804d4b0");
void send086bc5a4(void *m, int k) __asm__("FUN_086be980");
void fin086bc5a4(void *m) __asm__("FUN_086be5a4");
void f086bc5a4(char *self, const P &p, unsigned char b, unsigned char c) __asm__("FUN_086bc5a4");
void f086bc5a4(char *self, const P &p, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    void *x = find086bc5a4(self + 28);
    if (x) {
        char m[44];
        mk086bc5a4(m, x, 0);
        put086bc5a4(m + 4, self + 32);
        int k = (int)0x80000002;
        S &s = putk086bc5a4(m + 4, k);
        char o[16];
        oc086bc5a4(o, p);
        putc086bc5a4(putc086bc5a4(wr086bc5a4(o, s), v[0]), v[1]);
        od086bc5a4(o);
        send086bc5a4(m, 0);
        fin086bc5a4(m);
    }
}
