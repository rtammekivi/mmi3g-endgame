/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

void sub08775f34(char *p) __asm__("FUN_08775f34");
void sub08776044(char *p) __asm__("FUN_08776044");
void f08775fc4(char *self) __asm__("FUN_08775fc4");
void f087760e8(char *self) __asm__("FUN_087760e8");
void f087760cc(char *self) __asm__("FUN_087760cc");

void f08775fc4(char *self)
{
    *(int *)(self + 0x1ab4) = 1;
    *(int *)(self + 0x1abc) = 1;
    sub08775f34(self);
}

void f087760cc(char *self)
{
    *(int *)(self + 0x1ab4) = 0;
    sub08776044(self);
}

void f087760e8(char *self)
{
    *(int *)(self + 0x1ab0) = 0;
    sub08776044(self);
}

struct G08777b3c;
extern G08777b3c *g09a39b38 __asm__("d_09a39b38");
void sub08777a98(G08777b3c *p) __asm__("FUN_08777a98");
int f08777b3c() __asm__("FUN_08777b3c");

int f08777b3c()
{
    if (g09a39b38)
        sub08777a98(g09a39b38);
    return 0;
}

struct S08771b14 {
    int m_0;
    char m_4[16];
};

S08771b14 *f08771b14(S08771b14 *d, const S08771b14 *s) __asm__("FUN_08771b14");

S08771b14 *f08771b14(S08771b14 *d, const S08771b14 *s)
{
    if (d != s) {
        d->m_0 = s->m_0;
        __builtin_memcpy(d->m_4, s->m_4, 16);
    }
    return d;
}

S08771b14 *f087b457c(S08771b14 *d, const S08771b14 *s) __asm__("FUN_087b457c");

S08771b14 *f087b457c(S08771b14 *d, const S08771b14 *s)
{
    if (d != s) {
        d->m_0 = s->m_0;
        __builtin_memcpy(d->m_4, s->m_4, 16);
    }
    return d;
}

long long f087a3108(char *self) __asm__("FUN_087a3108");

long long f087a3108(char *self)
{
    return *(long long *)(self + 0xfc + 8);
}

void sub087a4780(int a, int b) __asm__("FUN_087a4780");
void f087a4ab8() __asm__("FUN_087a4ab8");

void f087a4ab8()
{
    sub087a4780(0, 0xffff);
}

struct S087a4b3c {
    int m_0;
    int m_4;
    short m_8;
};

void f087a4b3c(S087a4b3c *self) __asm__("FUN_087a4b3c");

void f087a4b3c(S087a4b3c *self)
{
    self->m_8 = 1;
    self->m_4 = 1;
}

struct T087a11ec {
    char m_0[24];
    short m_24;
};

int sub0836bf20(T087a11ec *d, const T087a11ec *s) __asm__("FUN_0836bf20");
T087a11ec *f087a11ec(T087a11ec *d, const T087a11ec *s) __asm__("FUN_087a11ec");

T087a11ec *f087a11ec(T087a11ec *d, const T087a11ec *s)
{
    sub0836bf20(d, s);
    d->m_24 = s->m_24;
    return d;
}

S08771b14 *f087d0220(S08771b14 *d, const S08771b14 *s) __asm__("FUN_087d0220");

S08771b14 *f087d0220(S08771b14 *d, const S08771b14 *s)
{
    if (d != s) {
        d->m_0 = s->m_0;
        __builtin_memcpy(d->m_4, s->m_4, 16);
    }
    return d;
}

int sub080641d0(void *d, const void *s) __asm__("FUN_080641d0");
int sub08327cc4(void *d, const void *s) __asm__("FUN_08327cc4");
int *f087cb70c(int *d, const int *s) __asm__("FUN_087cb70c");

int *f087cb70c(int *d, const int *s)
{
    if (d != s) {
        sub080641d0(d, s);
        sub08327cc4(d + 1, s + 1);
    }
    return d;
}
