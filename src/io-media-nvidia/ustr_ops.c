/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};
extern const uchar16 ustr_term __asm__("d_082a6f60");
void ustr_replace_aux(struct ustr *s, uchar16 *b, uchar16 *e, unsigned n, uchar16 c) __asm__("FUN_080bad60");
void ustr_append_aux(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080bae00");
void ustr_assign_buf(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");
void ustr_append_buf(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baf80");
void ustr_leak_hard(struct ustr *s) __asm__("FUN_080afe00");
struct ustr *ustr_replace_buf(struct ustr *s, unsigned pos, unsigned n1, const uchar16 *p, unsigned n2) __asm__("FUN_080bb080");

static inline struct ustr_rep *ustr_rep(const struct ustr *s)
{
    return (struct ustr_rep *)s->p - 1;
}

struct ustr *ustr_assign_nc(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080ba420");
struct ustr *ustr_assign_nc(struct ustr *s, unsigned n, uchar16 c)
{
    ustr_replace_aux(s, s->p, s->p + ustr_rep(s)->len, n, c);
    return s;
}

struct ustr *ustr_append_nc(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080ba464");
struct ustr *ustr_append_nc(struct ustr *s, unsigned n, uchar16 c)
{
    ustr_append_aux(s, n, c);
    return s;
}

const uchar16 *ustr_c_str(const struct ustr *s) __asm__("FUN_080ba500");

static inline unsigned u16_len(const uchar16 *p)
{
    const uchar16 *e = p;

    while (*e)
        e++;
    return e - p;
}

struct ustr *ustr_assign(struct ustr *s, const struct ustr *o) __asm__("FUN_080ba480");
struct ustr *ustr_assign(struct ustr *s, const struct ustr *o)
{
    const uchar16 *p = ustr_c_str(o);

    ustr_assign_buf(s, p, u16_len(p));
    return s;
}

struct ustr *ustr_append(struct ustr *s, const struct ustr *o) __asm__("FUN_080ba4c0");
struct ustr *ustr_append(struct ustr *s, const struct ustr *o)
{
    const uchar16 *p = ustr_c_str(o);

    ustr_append_buf(s, p, u16_len(p));
    return s;
}

const uchar16 *ustr_c_str(const struct ustr *s)
{
    uchar16 *d = s->p;

    d[ustr_rep(s)->len] = ustr_term;
    return d;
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

static inline _Bool is_leaked(const struct ustr_rep *r)
{
    return r->ref < 0;
}

static inline void ustr_leak(struct ustr *s)
{
    if (!is_leaked(ustr_rep(s)))
        ustr_leak_hard(s);
}

static inline uchar16 *ustr_begin(struct ustr *s)
{
    ustr_leak(s);
    return mk_it(s->p);
}

static inline uchar16 *ustr_end(struct ustr *s)
{
    ustr_leak(s);
    return mk_it(s->p + ustr_size(s));
}

static inline struct ustr *ustr_replace_it(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2)
{
    return ustr_replace_buf(s, i1 - mk_it(s->p), i2 - i1, k1, k2 - k1);
}

static inline uchar16 *ustr_erase(struct ustr *s, uchar16 *first, uchar16 *last)
{
    unsigned i = first - mk_it(s->p);

    ustr_replace_it(s, first, last, s->p, s->p);
    ustr_rep(s)->ref = -1;
    return mk_it(s->p) + i;
}

void ustr_clear(struct ustr *s) __asm__("FUN_080ba520");
void ustr_clear(struct ustr *s)
{
    ustr_erase(s, ustr_begin(s), ustr_end(s));
}
