/* cflags: -gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
void f089f7320(char *p, char v) __asm__("FUN_089f7320");
void f089f7320(char *p, char v) { *p = v; }
unsigned long long f089f7340(unsigned char *p) __asm__("FUN_089f7340");
unsigned long long f089f7340(unsigned char *p) { return *p; }
void f089f7360(short *p, short v) __asm__("FUN_089f7360");
void f089f7360(short *p, short v) { *p = v; }
unsigned long long f089f7380(unsigned short *p) __asm__("FUN_089f7380");
unsigned long long f089f7380(unsigned short *p) { return *p; }
void f089f73a0(int *p, int v) __asm__("FUN_089f73a0");
void f089f73a0(int *p, int v) { *p = v; }
unsigned long long f089f73c0(unsigned *p) __asm__("FUN_089f73c0");
unsigned long long f089f73c0(unsigned *p) { return *p; }
void f089f73e0(long long *p, long long v) __asm__("FUN_089f73e0");
void f089f73e0(long long *p, long long v) { *p = v; }
long long f089f7400(long long *p) __asm__("FUN_089f7400");
long long f089f7400(long long *p) { return *p; }
int f089f75ae(int *p) __asm__("FUN_089f75ae");
int f089f75ae(int *p) { return *p; }
void f089f7e18(int *p) __asm__("FUN_089f7e18");
void f089f7e18(int *p) { p[8]++; }
void f089f7e2e(int *p) __asm__("FUN_089f7e2e");
void f089f7e2e(int *p) { p[8] = 0; }
int f089f758c(char *self, int i) __asm__("FUN_089f758c");
int f089f758c(char *self, int i)
{
    *(int *)(*(char **)(self + 8) + (i - 1) * 16 + 68) = 0;
    return 1;
}
int g075ae() __asm__("FUN_089f75ae");
int h9a28(int, int) __asm__("FUN_08a434f0");
int f089f9a28(int, int a) __asm__("FUN_089f9a28");
int f089f9a28(int, int a)
{
    h9a28(g075ae(), a);
    return 0;
}
void h9c24(int, int, int) __asm__("FUN_08a44ca4");
void f089f9c24(int, int a) __asm__("FUN_089f9c24");
void f089f9c24(int, int a) { h9c24(g075ae(), a, 0); }
void ha2ec(int, int) __asm__("FUN_08a4285c");
void f089fa2ec(int, int a) __asm__("FUN_089fa2ec");
void f089fa2ec(int, int a) { ha2ec(g075ae(), a); }
void hf438(int, int) __asm__("FUN_08a16fe0");
void f089ff438(int, int a) __asm__("FUN_089ff438");
void f089ff438(int, int a) { hf438(g075ae(), a); }
void hf404(int, int, int) __asm__("FUN_08a17a50");
void f089ff404(int, int a, int b) __asm__("FUN_089ff404");
void f089ff404(int, int a, int b) { hf404(g075ae(), a, b); }
void h9a58(int, int, int, int) __asm__("FUN_08a447f0");
void f089f9a58(int, int a, int b, int c) __asm__("FUN_089f9a58");
void f089f9a58(int, int a, int b, int c) { h9a58(g075ae(), a, b, c); }
void ha2b0(int, int, int, int) __asm__("FUN_08a44634");
void f089fa2b0(int, int a, int b, int c) __asm__("FUN_089fa2b0");
void f089fa2b0(int, int a, int b, int c) { ha2b0(g075ae(), a, b, c); }
int f089ff7b4(int *p) __asm__("FUN_089ff7b4");
int f089ff7b4(int *p)
{
    p[0] = 0;
    p[1] = 0;
    return 1;
}
void gdel(int) __asm__("FUN_08b03ec4");
void f089ff7cc(int *p) __asm__("FUN_089ff7cc");
void f089ff7cc(int *p)
{
    if (*p)
        gdel(*p);
}
void f089fbca0(int *p) __asm__("FUN_089fbca0");
void f089fbca0(int *p)
{
    if (*p) {
        gdel(*p);
        *p = 0;
    }
}
void gcd8(char *, int, int) __asm__("FUN_089fca38");
void f089fcad8(char *self) __asm__("FUN_089fcad8");
void f089fcad8(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    gcd8(self, o[4], o[5]);
}
void g8890(char *, int, int) __asm__("FUN_089fd7fc");
void f089fd890(char *self) __asm__("FUN_089fd890");
void f089fd890(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    g8890(self, o[5], o[6]);
}
void g5918(char *, int *) __asm__("FUN_089fcd08");
void f089fcd78(char *self) __asm__("FUN_089fcd78");
void f089fcd78(char *self)
{
    g5918(self, *(int **)(self + 0x2ac) + 4);
}
