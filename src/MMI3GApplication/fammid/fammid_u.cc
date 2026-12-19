/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S082876e8 {
    int a;
    unsigned char b;
    unsigned char c[3];
};
void g1082876e8(unsigned char *p) __asm__("FUN_08287284");
void *ms082876e8(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void g2082876e8(S082876e8 *s) __asm__("FUN_08287228");
int g3082876e8(void *k) __asm__("FUN_082870fc");
extern char k082876e8[] __asm__("d_09c9aec4");
void g4082876e8(void *self, S082876e8 *s, int v) __asm__("FUN_08287140");
void f082876e8(void *self) __asm__("FUN_082876e8");
void f082876e8(void *self)
{
    S082876e8 s;
    g1082876e8(s.c);
    ms082876e8(&s, 0, sizeof s);
    s.a = 12;
    s.b = 64;
    g2082876e8(&s);
    g4082876e8(self, &s, g3082876e8(k082876e8));
}

struct S08287750 {
    int a;
    unsigned char b;
    unsigned char c[3];
};
void g108287750(unsigned char *p) __asm__("FUN_08287284");
void *ms08287750(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void g208287750(S08287750 *s) __asm__("FUN_08287228");
int g308287750(void *k) __asm__("FUN_082870fc");
extern char k08287750[] __asm__("d_09c9aec4");
void g408287750(void *self, S08287750 *s, int v) __asm__("FUN_08287140");
void f08287750(void *self) __asm__("FUN_08287750");
void f08287750(void *self)
{
    S08287750 s;
    g108287750(s.c);
    ms08287750(&s, 0, sizeof s);
    s.a = 12;
    s.b = -64;
    g208287750(&s);
    g408287750(self, &s, g308287750(k08287750));
}

struct S08287844 {
    int a;
    unsigned char b;
    unsigned char c[3];
};
void g108287844(unsigned char *p) __asm__("FUN_08287284");
void *ms08287844(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void g208287844(S08287844 *s) __asm__("FUN_08287228");
int g308287844(void *k) __asm__("FUN_082870fc");
extern char k08287844[] __asm__("d_09c9aec4");
void g408287844(void *self, S08287844 *s, int v) __asm__("FUN_08287140");
void f08287844(void *self) __asm__("FUN_08287844");
void f08287844(void *self)
{
    S08287844 s;
    g108287844(s.c);
    ms08287844(&s, 0, sizeof s);
    s.a = 10;
    s.b = 0;
    g208287844(&s);
    g408287844(self, &s, g308287844(k08287844));
}
