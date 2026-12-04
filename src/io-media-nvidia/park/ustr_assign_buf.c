/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _ZSt20__throw_length_errorPKc=0x08045468 memcpy=0x0804524c memmove=0x080450d8 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};
void *memcpy(void *d, const void *s, unsigned n);
void *memmove(void *d, const void *s, unsigned n);
void throw_length_error(const char *s) __asm__("_ZSt20__throw_length_errorPKc");
extern const char s_assign[] __asm__("s_082a6d60");
static const uchar16 ustr_zero = 0;
struct ustr *ustr_replace_safe(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2) __asm__("FUN_080baee0");

static inline struct ustr_rep *ustr_rep(const struct ustr *s)
{
    return (struct ustr_rep *)s->p - 1;
}

static inline unsigned ustr_size(const struct ustr *s)
{
    return ustr_rep(s)->len;
}

static inline uchar16 *mk_it(uchar16 *p)
{
    uchar16 *const *r = &p;

    return *r;
}

static inline uchar16 *tcopy(uchar16 *d, const uchar16 *s, unsigned n)
{
    return (uchar16 *)memcpy(d, s, n * sizeof(uchar16));
}

static inline uchar16 *tmove(uchar16 *d, const uchar16 *s, unsigned n)
{
    return (uchar16 *)memmove(d, s, n * sizeof(uchar16));
}

static inline void tassign1(uchar16 *d, const uchar16 *c)
{
    *d = *c;
}

static inline _Bool less_r(const uchar16 *const *a, const uchar16 *const *b)
{
    return *a < *b;
}

static inline _Bool ptr_less(const uchar16 *a, const uchar16 *b)
{
    return less_r(&a, &b);
}

static inline _Bool is_shared(const struct ustr_rep *r)
{
    return r->ref > 0;
}

struct ustr *ustr_assign_buf(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");
struct ustr *ustr_assign_buf(struct ustr *s, const uchar16 *p, unsigned n)
{
    if (n > 0x1ffffffe)
        throw_length_error(s_assign);
    if (is_shared(ustr_rep(s)) || ptr_less(p, s->p) || ptr_less(s->p + ustr_size(s), p))
        return ustr_replace_safe(s, mk_it(s->p), mk_it(s->p + ustr_size(s)), p, p + n);
    else {
        const unsigned pos = p - s->p;

        if (pos >= n)
            tcopy(s->p, p, n);
        else if (pos)
            tmove(s->p, p, n);
        ustr_rep(s)->len = n;
        s->p[n] = 0;
        return s;
    }
}
