/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char sf0855cb80[] __asm__("s_0955cd40");
int g0855cb80(char *, char *, int, int, int, int) __asm__("FUN_08dcae68");
int f0855cb80(char *self, int a, int b, int c, int d) __asm__("FUN_0855cb80");
int f0855cb80(char *self, int a, int b, int c, int d)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g0855cb80(p, self, a, b, c, d);
    hbAssertFailed(0x8d4, sf0855cb80);
    return 0;
}
extern const char sf0857e6e4[] __asm__("s_09569268");
int g0857e6e4(char *, char *, int, int, int, int) __asm__("FUN_0872c758");
int f0857e6e4(char *self, int a, int b, int c, int d) __asm__("FUN_0857e6e4");
int f0857e6e4(char *self, int a, int b, int c, int d)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g0857e6e4(p, self, a, b, c, d);
    hbAssertFailed(0x56f, sf0857e6e4);
    return 0;
}
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char sf085e1bc0[] __asm__("s_09593970");
void f085e1bc0(int *self) __asm__("FUN_085e1bc0");
void f085e1bc0(int *self)
{
    if (*self)
        hbAssertFailed(0xb1, sf085e1bc0);
}
extern const char sf085fbff4[] __asm__("s_0959b544");
unsigned char f085fbff4(char *self, unsigned i) __asm__("FUN_085fbff4");
unsigned char f085fbff4(char *self, unsigned i)
{
    if (i <= 25)
        return self[i];
    hbAssertFailed(104, sf085fbff4);
    return 0;
}
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char sf08541294[] __asm__("s_09554678");
int g08541294(char *) __asm__("FUN_08541550");
short h08541294(int *, int) __asm__("FUN_0854126c");
void f08541294(char *self) __asm__("FUN_08541294");
void f08541294(char *self)
{
    char *p = *(char **)(self + 16);
    if (p) {
        short *q = (short *)(self + 24);
        int t = g08541294(p + 20);
        short r = h08541294(&t, *(int *)(self + 20));
        *q = r;
        if (r == 0x7fff)
            hbAssertFailed(122, sf08541294);
    }
}
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char sf[] __asm__("s_0954b46c");
int *errp() __asm__("FUN_0804acc0");
int g085187a0(char *) __asm__("FUN_0804c6c8");
void h085187a0(char *) __asm__("FUN_0805e7a0");
int f085187a0(int u, char *a) __asm__("FUN_085187a0");
int g085186d8(char *) __asm__("FUN_0804c770");
int f085186d8(int u, char *a, char *b) __asm__("FUN_085186d8");

int f085187a0(int u, char *a)
{
    if (!a) {
        hbAssertFailed(0xc3, sf);
        *errp() = 22;
        return -1;
    }
    g085187a0(a + 0x84);
    char *p = *(char **)(a + 152);
    if (p) {
        h085187a0(p);
        *(int *)(a + 152) = 0;
    }
    return 0;
}
int f085186d8(int u, char *a, char *b)
{
    if (!a) {
        hbAssertFailed(0xa9, sf);
        *errp() = 22;
        return -1;
    }
    if (!b)
        b = a + 8;
    int e = g085186d8(b + 0x84);
    if (e) {
        hbAssertFailed(0xaf, sf);
        *errp() = e;
        return -1;
    }
    return 0;
}
extern char vt085fc0ec[] __asm__("d_0959b4f4");
extern const char s085fc0ec[] __asm__("s_0959b544");
int a085fc0ec(char *) __asm__("FUN_0808001c");
int b085fc0ec(char *) __asm__("FUN_08082e10");
void c085fc0ec(char *) __asm__("FUN_0807ff4c");
void d085fc0ec(char *) __asm__("FUN_08c78280");
void e085fc0ec(char *) __asm__("FUN_0807e414");
void f085fc154(char *self) __asm__("FUN_085fc154");
void f085fc154(char *self)
{
    *(char **)self = vt085fc0ec;
    char *x = self + 44;
    if (!a085fc0ec(x) && b085fc0ec(x) > 2)
        hbAssertFailed(49, s085fc0ec);
    c085fc0ec(x);
    d085fc0ec(self);
    e085fc0ec(self);
}
