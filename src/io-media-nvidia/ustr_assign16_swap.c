/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct urep {
    unsigned size, cap;
    int ref;
};
void ustr_clear(struct ustr *s) __asm__("FUN_080ba520");
struct ustr *ustr_assign_n(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");
void ustr_leak(struct ustr *s) __asm__("FUN_080afe00");
struct ustr *ustr_assign16_swap(struct ustr *s, const uchar16 *p) __asm__("FUN_080b81e0");

static inline int ustr_leaked(struct ustr *s)
{
    return ((struct urep *)s->p - 1)->ref < 0;
}

static inline uchar16 *ustr_begin(struct ustr *s)
{
    if (!ustr_leaked(s))
        ustr_leak(s);
    return s->p;
}

static inline uchar16 *ustr_end(struct ustr *s)
{
    if (!ustr_leaked(s))
        ustr_leak(s);
    return s->p + ((struct urep *)s->p - 1)->size;
}

static inline int it_ne(uchar16 *a, uchar16 *b)
{
    return a != b;
}

struct ustr *ustr_assign16_swap(struct ustr *s, const uchar16 *p)
{
    if (p) {
        const uchar16 *e = p;
        uchar16 *it;
        while (*e)
            e++;
        ustr_assign_n(s, p, e - p);
        for (it = ustr_begin(s); it_ne(it, ustr_end(s)); it++)
            *it = (uchar16)((*it & 0xff00) >> 8 | (*it & 0xff) << 8);
    } else
        ustr_clear(s);
    return s;
}
