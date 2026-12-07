/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void del(void *p) __asm__("FUN_0807e414");

extern const char vt0879aa68a[] __asm__("d_095fe404");
extern const char vt0879aa68b[] __asm__("d_095fe4bc");
void sub0879aa68a(void *p) __asm__("FUN_08077774");
void sub0879aa68b(void *p) __asm__("FUN_09182574");
void sub0879aa68c(void *p) __asm__("FUN_0918c478");
void sub0879aa68d(void *p) __asm__("FUN_08794924");
void sub0879aa68e(void *p) __asm__("FUN_08463194");
void sub0879aa68f(void *p) __asm__("FUN_087ad590");
void f0879aa68(char *self) __asm__("FUN_0879aa68");

void f0879aa68(char *self)
{
    char *sub = self + 32;
    *(const char **)self = vt0879aa68a;
    *(const char **)sub = vt0879aa68b;
    sub0879aa68a(self + 0x5fc);
    sub0879aa68b(self + 0x5cc);
    sub0879aa68c(self + 0x594);
    sub0879aa68d(self + 48);
    sub0879aa68e(sub);
    sub0879aa68f(self);
    del(self);
}

extern const char vt087a3144[] __asm__("d_096020bc");
extern const char vt087a3144b[] __asm__("d_09602144");
extern const char vt087a3144c[] __asm__("d_09602184");
void sub087a3144a(void *p, void *q) __asm__("FUN_0879cea0");
void sub087a3144b(void *p) __asm__("FUN_08776d68");
void sub087a3144c(void *p) __asm__("FUN_080afab8");
void sub087a3144d(void *p) __asm__("FUN_087d2f78");
void f087a3144(char *self) __asm__("FUN_087a3144");

void f087a3144(char *self)
{
    *(const char **)self = vt087a3144;
    *(const char **)(self + 4) = vt087a3144 + 116;
    *(const char **)(self + 20) = vt087a3144b;
    *(const char **)(self + 24) = vt087a3144c;
    sub087a3144a(self, self + 0x188);
    sub087a3144a(self, self + 0x18c);
    sub087a3144b(self + 0x1e0);
    sub087a3144c(self + 0x1c0);
    sub087a3144d(self);
    del(self);
}

extern const char vt087976dca[] __asm__("d_095fb50c");
extern const char vt087976dcb[] __asm__("d_095fb5c4");
void sub087976dca(void *p) __asm__("FUN_08077774");
void sub087976dcb(void *p) __asm__("FUN_09182574");
void sub087976dcc(void *p) __asm__("FUN_0918c478");
void sub087976dcd(void *p) __asm__("FUN_0879a60c");
void sub087976dce(void *p) __asm__("FUN_0879cb98");
void sub087976dcf(void *p) __asm__("FUN_087aa5e4");
void sub087976dcg(void *p) __asm__("FUN_087c0e40");
void sub087976dch(void *p) __asm__("FUN_08463194");
void sub087976dci(void *p) __asm__("FUN_087ad590");
void f087976dc(char *self) __asm__("FUN_087976dc");

void f087976dc(char *self)
{
    char *sub = self + 32;
    void (*f)(void *) = sub087976dca;
    *(const char **)self = vt087976dca;
    *(const char **)sub = vt087976dcb;
    f(self + 0x10c8);
    sub087976dcb(self + 0x1098);
    f(self + 0x1084);
    sub087976dcc(self + 0x1048);
    sub087976dcd(self + 0x954);
    sub087976dce(self + 0x948);
    sub087976dcf(self + 0x6d0);
    sub087976dcg(self + 48);
    sub087976dch(sub);
    sub087976dci(self);
    del(self);
}

extern const char vt0879d5a4a[] __asm__("d_095ffd38");
extern const char vt0879d5a4b[] __asm__("d_095ffde4");
extern const char vt0879d5a4c[] __asm__("d_095ffdf8");
void sub0879d5a4a(void *p, void *q) __asm__("FUN_0918d6cc");
void sub0879d5a4b(void *p) __asm__("FUN_0918d65c");
void sub0879d5a4c(void *p) __asm__("FUN_0844cc2c");
void sub0879d5a4d(void *p) __asm__("FUN_08465af8");
void sub0879d5a4e(void *p) __asm__("FUN_08094ab4");
void sub0879d5a4f(void *p) __asm__("FUN_0918de38");
void sub0879d5a4g(void *p) __asm__("FUN_08466704");
void sub0879d5a4h(void *p) __asm__("FUN_080857fc");
void f0879d5a4(char *self) __asm__("FUN_0879d5a4");

void f0879d5a4(char *self)
{
    char *sub = self + 32;
    char *sub16 = self + 16;
    *(const char **)self = vt0879d5a4a;
    *(const char **)(self + 16) = vt0879d5a4b;
    *(const char **)sub = vt0879d5a4c;
    sub0879d5a4a(*(char **)(self + 60), sub);
    sub0879d5a4b(*(char **)(self + 60));
    sub0879d5a4c(*(char **)(self + 48));
    sub0879d5a4d(*(char **)(self + 56));
    sub0879d5a4c(*(char **)(self + 52));
    sub0879d5a4e(self + 100);
    sub0879d5a4e(self + 84);
    sub0879d5a4e(self + 68);
    sub0879d5a4f(sub);
    sub0879d5a4g(sub16);
    sub0879d5a4h(self);
    del(self);
}

struct S087932bc {
    const char *m_0;
    int m_4;
    char m_8[24];
    const char *m_32;
};
struct Item087932bc {
    int m_0;
    void **m_4;
};
extern const char vt087932bca[] __asm__("d_095f9460");
extern const char vt087932bcb[] __asm__("d_095f94b0");
Item087932bc *get087932bc(void *p, int i) __asm__("FUN_08317f14");
void sub087932bca(void *p) __asm__("FUN_087cb428");
void sub087932bcb(void *p) __asm__("FUN_087cb19c");
void sub087932bcc(void *p) __asm__("FUN_087c440c");
void sub087932bcd(void *p) __asm__("FUN_08f5b448");
void f087932bc(S087932bc *self) __asm__("FUN_087932bc");

void f087932bc(S087932bc *self)
{
    self->m_0 = vt087932bca;
    self->m_32 = vt087932bcb;
    for (int i = 0; i < self->m_4; i++) {
        void **p = get087932bc((char *)self + 4, i)->m_4;
        if (p)
            ((void (*)(void **))((char **)*p)[1])(p);
    }
    sub087932bca((char *)self + 0x1e6c);
    sub087932bcb((char *)self + 0x1e44);
    sub087932bcc((char *)self + 36);
    sub087932bcd(self);
    del(self);
}
