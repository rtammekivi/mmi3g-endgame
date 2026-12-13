/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern char vt87a6318[] __asm__("d_09603d6c");
struct Raw87a6318;
extern Raw87a6318 *inst87a6318 __asm__("d_09a39d18");
struct Raw87a6318 {
    char *m_vptr;
    int m_4;
    int m_8[14];
    struct G { int a; long long b; long long c; int d[6]; } m_64;
    int m_108[7];
    int m_136;
};
void sub87a6318(int *p) __asm__("FUN_087a5660");
void ctor87a6318(Raw87a6318 *self, int a) __asm__("FUN_087a6318");
void ctor87a6318(Raw87a6318 *self, int a)
{
    register int z __asm__("r8") = 0;
    self->m_vptr = vt87a6318;
    self->m_4 = a;
    self->m_64.a = z;
    self->m_64.b = 0;
    self->m_64.c = 0;
    self->m_64.d[0] = z;
    self->m_64.d[1] = z;
    self->m_64.d[2] = z;
    self->m_64.d[3] = z;
    self->m_64.d[4] = z;
    self->m_64.d[5] = z;
    self->m_8[0] = z;
    self->m_8[1] = z;
    self->m_8[2] = z;
    self->m_8[3] = z;
    self->m_8[4] = z;
    self->m_8[5] = z;
    self->m_8[6] = z;
    self->m_8[7] = z;
    self->m_8[8] = z;
    self->m_8[9] = z;
    self->m_8[10] = z;
    self->m_8[11] = z;
    self->m_8[12] = z;
    self->m_8[13] = z;
    sub87a6318(self->m_108);
    self->m_136 = z;
    inst87a6318 = self;
}

struct E087d1d28 {
    int m_a[6];
    int m_s[10];
    int m_b[6];
    int m_88[4];
    int m_104[5];
    int m_124[10];
    int m_164;
};
void strCopy087d1d28(int *d, const int *s) __asm__("FUN_08078b38");
void cp88_087d1d28(int *d, const int *s) __asm__("FUN_0806c508");
void cp104_087d1d28(int *d, const int *s) __asm__("FUN_087d1a14");
void cp124_087d1d28(int *d, const int *s) __asm__("FUN_08780498");
void copy087d1d28(E087d1d28 *d, const E087d1d28 *s) __asm__("FUN_087d1d28");
void copy087d1d28(E087d1d28 *d, const E087d1d28 *s)
{
    int a1 = s->m_a[1];
    d->m_a[0] = s->m_a[0];
    d->m_a[2] = s->m_a[2];
    d->m_a[3] = s->m_a[3];
    d->m_a[1] = a1;
    d->m_a[4] = s->m_a[4];
    d->m_a[5] = s->m_a[5];
    strCopy087d1d28(&d->m_s[0], &s->m_s[0]);
    strCopy087d1d28(&d->m_s[1], &s->m_s[1]);
    strCopy087d1d28(&d->m_s[2], &s->m_s[2]);
    strCopy087d1d28(&d->m_s[3], &s->m_s[3]);
    strCopy087d1d28(&d->m_s[4], &s->m_s[4]);
    strCopy087d1d28(&d->m_s[5], &s->m_s[5]);
    strCopy087d1d28(&d->m_s[6], &s->m_s[6]);
    strCopy087d1d28(&d->m_s[7], &s->m_s[7]);
    strCopy087d1d28(&d->m_s[8], &s->m_s[8]);
    strCopy087d1d28(&d->m_s[9], &s->m_s[9]);
    d->m_b[0] = s->m_b[0];
    d->m_b[1] = s->m_b[1];
    d->m_b[2] = s->m_b[2];
    d->m_b[3] = s->m_b[3];
    d->m_b[4] = s->m_b[4];
    d->m_b[5] = s->m_b[5];
    cp88_087d1d28(d->m_88, s->m_88);
    cp104_087d1d28(d->m_104, s->m_104);
    cp124_087d1d28(d->m_124, s->m_124);
    d->m_164 = s->m_164;
}
