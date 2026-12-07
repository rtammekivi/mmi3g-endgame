/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct S087a4e70 {
    const char *m_0;
    const char *m_4;
    const char *m_8;
    char m_c[12];
    const char *m_18;
};
extern const char d087a4e70a[] __asm__("d_09603924");
extern const char d087a4e70b[] __asm__("d_096039c0");
extern const char d087a4e70c[] __asm__("d_09603a00");
extern const char d087a4e70d[] __asm__("d_09603a14");
void base087a4e70(void *self) __asm__("FUN_087c1028");
void f087a4e70(S087a4e70 *self) __asm__("FUN_087a4e70");

void f087a4e70(S087a4e70 *self)
{
    self->m_0 = d087a4e70a;
    self->m_4 = d087a4e70b;
    self->m_8 = d087a4e70c;
    self->m_18 = d087a4e70d;
    base087a4e70(self);
}

struct L08791530 {
    int m_0;
    int m_4;
    char *m_8;
};
int pred08791530(void *q, void *item) __asm__("FUN_08f7401c");
int f08791530(L08791530 *self, void *q) __asm__("FUN_08791530");

int f08791530(L08791530 *self, void *q)
{
    int i = -1;
    int n = self->m_0;
    if (n > 0) {
        i = n;
        int off = n * 24;
        for (;;) {
            i--;
            off -= 24;
            if (i == -1)
                break;
            if (pred08791530(q, self->m_8 + off))
                return i;
        }
    }
    return i;
}

struct S08793354 {
    const char *m_0;
    int m_4;
    char m_8[24];
    const char *m_32;
};
struct Item08793354 {
    int m_0;
    void **m_4;
};
extern const char vt08793354a[] __asm__("d_095f9460");
extern const char vt08793354b[] __asm__("d_095f94b0");
Item08793354 *get08793354(void *p, int i) __asm__("FUN_08317f14");
void sub08793354a(void *p) __asm__("FUN_087cb428");
void sub08793354b(void *p) __asm__("FUN_087cb19c");
void sub08793354c(void *p) __asm__("FUN_087c440c");
void sub08793354d(void *p) __asm__("FUN_08f5b448");
void f08793354(S08793354 *self) __asm__("FUN_08793354");

void f08793354(S08793354 *self)
{
    self->m_0 = vt08793354a;
    self->m_32 = vt08793354b;
    for (int i = 0; i < self->m_4; i++) {
        void **p = get08793354((char *)self + 4, i)->m_4;
        if (p)
            ((void (*)(void **))((char **)*p)[1])(p);
    }
    sub08793354a((char *)self + 0x1e6c);
    sub08793354b((char *)self + 0x1e44);
    sub08793354c((char *)self + 36);
    sub08793354d(self);
}
