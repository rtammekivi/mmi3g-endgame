/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZSt20__throw_length_errorPKc=0x08045468 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};
void throw_length_error(const char *s) __asm__("_ZSt20__throw_length_errorPKc");
extern const char s_resize[] __asm__("s_082a6d48");
struct ustr *ustr_append_aux(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080bae00");
struct ustr *ustr_replace_buf(struct ustr *s, unsigned pos, unsigned n1, const uchar16 *p, unsigned n2) __asm__("FUN_080bb080");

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

static inline uchar16 *ustr_check(struct ustr *s, unsigned pos)
{
    return mk_it(mk_it(s->p) + pos);
}

static inline uchar16 *ustr_fold(struct ustr *s, unsigned pos, unsigned off)
{
    const unsigned rest = ustr_size(s) - pos;
    const _Bool testn = !(rest <= off);
    const unsigned newoff = testn ? off : rest;

    return mk_it(mk_it(mk_it(s->p) + pos) + newoff);
}

static inline struct ustr *ustr_replace_it(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2)
{
    return ustr_replace_buf(s, i1 - mk_it(s->p), i2 - i1, k1, k2 - k1);
}

static inline struct ustr *ustr_erase(struct ustr *s, unsigned pos, unsigned n)
{
    return ustr_replace_it(s, ustr_check(s, pos), ustr_fold(s, pos, n), s->p, s->p);
}

void ustr_resize(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080ba9a0");
void ustr_resize(struct ustr *s, unsigned n, uchar16 c)
{
    unsigned size;

    if (n > 0x1ffffffe)
        throw_length_error(s_resize);
    size = ustr_size(s);
    if (size < n)
        ustr_append_aux(s, n - size, c);
    else if (n < size)
        ustr_erase(s, n, -1);
}
