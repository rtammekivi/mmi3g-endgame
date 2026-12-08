/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin */
extern "C" {
unsigned strlen22(const char *) __asm__("FUN_0804cc08");
void *malloc22(unsigned) __asm__("FUN_0805e5e0");
void *realloc22(void *, unsigned) __asm__("FUN_0805e680");
void *memcpy22(void *, const void *, unsigned) __asm__("FUN_08049910");

char *dup0907d8ec(const char *s, unsigned n) __asm__("FUN_0907d8ec");
char *dup0907d8ec(const char *s, unsigned n)
{
    if (!s)
        return 0;
    if (!n)
        n = strlen22(s);
    char *r = (char *)malloc22(n + 1);
    if (r) {
        memcpy22(r, s, n);
        r[n] = 0;
    }
    return r;
}
int fmt22(char *, int *, int, int) __asm__("FUN_0804b13c");

char *fmt0907d858(int ap) __asm__("FUN_0907d858");
char *fmt0907d858(int ap)
{
    int a[2];
    a[1] = ap;
    a[0] = ap;
    int n = fmt22(0, &a[0], 0, 0);
    if (n < 0)
        return 0;
    char *r = (char *)malloc22(n + 1);
    fmt22(r, &a[1], n, 0);
    r[n] = 0;
    return r;
}

struct Buf22 {
    char *p;
    int cap;
};
void grow0907f4d8(Buf22 *b, int n) __asm__("FUN_0907f4d8");
void grow0907f4d8(Buf22 *b, int n)
{
    if ((b->p == 0) & (n != 0)) {
        b->p = (char *)malloc22(n);
        b->cap = n;
    } else if (n > b->cap) {
        b->p = (char *)realloc22(b->p, n);
        b->cap = n;
    }
}

struct Arena22 {
    int pad0;
    int m4, m8, m12, m16;
    int pad20[2];
    int *p28;
    int *p32;
    int *p36;
    int *p40;
    int *p44;
};
void shrink0907e410(Arena22 *a) __asm__("FUN_0907e410");
void shrink0907e410(Arena22 *a)
{
    if (a->p44)
        a->p44 = (int *)realloc22(a->p44, (a->m4 + a->m8 + a->m12) * 4);
    if (a->p28)
        a->p28 = (int *)realloc22(a->p28, a->m4 * 4);
    if (a->p40)
        a->p40 = (int *)realloc22(a->p40, a->m16 << 3);
    if (a->p32)
        a->p32 = (int *)realloc22(a->p32, a->m8 * 4);
    if (a->p36)
        a->p36 = (int *)realloc22(a->p36, a->m12 * 12);
}

int len22(const char *, int *) __asm__("FUN_0907f528");
int dec22(const char *, char *, int, int *) __asm__("FUN_0907f5ac");
char *decode0907f754(Buf22 *b, const char *s, int *outLen, int *err) __asm__("FUN_0907f754");
char *decode0907f754(Buf22 *b, const char *s, int *outLen, int *err)
{
    if (err)
        *err = 0;
    int n = len22(s, err);
    if (outLen)
        *outLen = n;
    if (!n)
        return 0;
    grow0907f4d8(b, n + 1);
    if (!dec22(s, b->p, n, err))
        return 0;
    return b->p;
}

extern const unsigned char tbl0907f528[] __asm__("s_0998e38c");
int len0907f528(const char *s, int *err) __asm__("FUN_0907f528");
int len0907f528(const char *s, int *err)
{
    if (err)
        *err = 0;
    int n = 0;
    while (*s) {
        unsigned c = tbl0907f528[(unsigned char)*s];
        if (c <= 96)
            n++;
        else if (c == 98) {
            if (err)
                *err = 17;
            return 0;
        }
        s++;
    }
    if (err && (n & 3))
        *err = 16;
    if (!n)
        return 0;
    do {
        s--;
        n--;
    } while (*s == 61);
    n++;
    return n * 3 / 4;
}
}
