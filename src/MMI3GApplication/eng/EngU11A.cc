/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9R08925220C1ERKiS1_=0x08121294 */

void *m08921b6c(void *, int, int) __asm__("FUN_0804b7cc");
void c08921b6c(char *, int, char *) __asm__("FUN_08921950");
void d08921b6c(char *) __asm__("FUN_08921974");
int f08921b6c(char *, char *) __asm__("FUN_08921b14");
int g08921b6c(char *s, int k) __asm__("FUN_08921b6c");
int g08921b6c(char *s, int k)
{
    char o[20];
    char buf[12];
    m08921b6c(buf, 0, 12);
    c08921b6c(o, k, buf);
    int r = f08921b6c(s, o);
    d08921b6c(o);
    return r;
}

void operator delete(void *);
extern char vt0892ae34[] __asm__("d_096d5430");
extern char *gl0892ae34 __asm__("d_09a50358");
void b0892ae34(char *) __asm__("FUN_0892ad18");
void r0892ae34(char *) __asm__("FUN_0871b7f0");
void s0892ae34(char *) __asm__("FUN_091a35c4");
void t0892ae34(char *) __asm__("FUN_091a3c44");
void u0892ae34(char *) __asm__("FUN_0871c5bc");
void v0892ae34(char *) __asm__("FUN_08953a78");

void d0892ad7c(char *self) __asm__("FUN_0892ad7c");
void d0892ad7c(char *self)
{
    char *s = self;
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892ae34;
    *(char **)a = vt0892ae34 + 64;
    *(char **)b = vt0892ae34 + 84;
    b0892ae34(self);
    s += 124;
    if (*(char **)(s + 8))
        r0892ae34(gl0892ae34);
    if (*(char **)(s + 12))
        s0892ae34(gl0892ae34);
    t0892ae34(b);
    u0892ae34(a);
    v0892ae34(self);
    operator delete(self);
}

extern char vt0892be30[] __asm__("d_096d589c");
extern char *gl0892be30 __asm__("d_09a50364");
void b0892be30(char *) __asm__("FUN_0892bdcc");
void r0892be30(char *) __asm__("FUN_0916a484");
void s0892be30(char *) __asm__("FUN_0916ebf8");
void t0892be30(char *) __asm__("FUN_0916f894");
void u0892be30(char *) __asm__("FUN_0916b294");
void v0892be30(char *) __asm__("FUN_08953a78");

void d0892be30(char *self) __asm__("FUN_0892be30");
void d0892be30(char *self)
{
    char *s = self;
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892be30;
    *(char **)a = vt0892be30 + 64;
    *(char **)b = vt0892be30 + 84;
    b0892be30(self);
    s += 124;
    if (*(char **)(s + 8))
        r0892be30(gl0892be30);
    if (*(char **)(s + 12))
        s0892be30(gl0892be30);
    t0892be30(b);
    u0892be30(a);
    v0892be30(self);
    operator delete(self);
}

struct R08925220 {
    int a, b;
    R08925220(const int &, const int &);
    R08925220(const R08925220 &);
};
int f08925220() __asm__("FUN_08921ac0");
int h08925220(char *, char *) __asm__("FUN_089251cc");
R08925220 g08925220(char *a, char *b) __asm__("FUN_08925220");
R08925220 g08925220(char *a, char *b)
{
    int x = f08925220();
    int y = h08925220(a, b);
    return R08925220(x, y);
}

R08925220 g08925270(char *s, int k) __asm__("FUN_08925270");
R08925220 g08925270(char *s, int k)
{
    char o[20];
    char buf[12];
    m08921b6c(buf, 0, 12);
    c08921b6c(o, k, buf);
    R08925220 r = g08925220(s, o);
    d08921b6c(o);
    return r;
}
