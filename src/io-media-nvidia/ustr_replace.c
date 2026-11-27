/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZSt20__throw_length_errorPKc=0x08045468 _ZSt20__throw_out_of_rangePKc=0x08045cf0 memcpy=0x0804524c */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};
struct input_tag {
    char c;
};
void *memcpy(void *d, const void *s, unsigned n);
void throw_length_error(const char *s) __asm__("_ZSt20__throw_length_errorPKc");
void throw_out_of_range(const char *s) __asm__("_ZSt20__throw_out_of_rangePKc");
extern const char s_replace[] __asm__("s_082a6da0");
extern const char s_m_replace[] __asm__("s_082a6dd0");
void ustr_mutate(struct ustr *s, unsigned pos, unsigned len1, unsigned len2) __asm__("FUN_080afe40");
struct ustr_rep *ustr_rep_create(unsigned cap, const void *a) __asm__("FUN_080b0120");
void ustr_reserve(struct ustr *s, unsigned n) __asm__("FUN_080bab80");
struct ustr *ustr_replace_input(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2, struct input_tag t) __asm__("FUN_080bb2e0");

static inline struct ustr_rep *ustr_rep(const struct ustr *s)
{
    return (struct ustr_rep *)s->p - 1;
}

static inline uchar16 *rep_data(struct ustr_rep *r)
{
    return (uchar16 *)(r + 1);
}

static inline uchar16 *tcopy(uchar16 *d, const uchar16 *s, unsigned n)
{
    return (uchar16 *)memcpy(d, s, n * sizeof(uchar16));
}

static inline void copy_chars(uchar16 *p, const uchar16 *k1, const uchar16 *k2)
{
    tcopy(p, k1, k2 - k1);
}

static inline uchar16 *mk_it(uchar16 *p)
{
    uchar16 *const *r = &p;

    return *r;
}

static inline uchar16 *it_add(uchar16 *p, unsigned n)
{
    return mk_it(p + n);
}

static inline unsigned ustr_max(void)
{
    return 0x1ffffffe;
}

static inline unsigned ustr_size(const struct ustr *s)
{
    return ustr_rep(s)->len;
}

static inline uchar16 *ustr_ibegin(const struct ustr *s)
{
    return s->p;
}

static inline void tassign1(uchar16 *d, const uchar16 *c)
{
    *d = *c;
}

static inline uchar16 *tassign(uchar16 *s, unsigned n, uchar16 a)
{
    uchar16 *p;

    for (p = s; p < s + n; ++p)
        tassign1(p, &a);
    return s;
}

static inline _Bool teq(const uchar16 *a, const uchar16 *b)
{
    return *a == *b;
}

static inline const uchar16 *tfind(const uchar16 *s, unsigned n, const uchar16 *a)
{
    const uchar16 *p;

    for (p = s; (unsigned)(p - s) < n; ++p)
        if (teq(p, a))
            return p;
    return 0;
}

static inline _Bool ptr_less(const uchar16 *a, const uchar16 *b)
{
    return a < b;
}

static inline _Bool is_shared(const struct ustr_rep *r)
{
    return r->ref > 0;
}

struct ustr *ustr_replace_aux(struct ustr *s, uchar16 *i1, uchar16 *i2, unsigned n2, uchar16 c) __asm__("FUN_080bad60");
struct ustr *ustr_replace_aux(struct ustr *s, uchar16 *i1, uchar16 *i2, unsigned n2, uchar16 c)
{
    const unsigned n1 = i2 - i1;
    const unsigned off1 = i1 - ustr_ibegin(s);

    if (ustr_max() - (ustr_size(s) - n1) <= n2)
        throw_length_error(s_replace);
    ustr_mutate(s, off1, n1, n2);
    if (n2)
        tassign(s->p + off1, n2, c);
    return s;
}

struct ustr *ustr_append_aux(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080bae00");
struct ustr *ustr_append_aux(struct ustr *s, unsigned n, uchar16 c)
{
    unsigned len = n + ustr_rep(s)->len;

    if (len > ustr_rep(s)->cap)
        ustr_reserve(s, len);
    return ustr_replace_aux(s, s->p + ustr_rep(s)->len, s->p + ustr_rep(s)->len, n, c);
}

unsigned ustr_find_c(const struct ustr *s, uchar16 c, unsigned pos) __asm__("FUN_080bae80");
unsigned ustr_find_c(const struct ustr *s, uchar16 c, unsigned pos)
{
    unsigned size = ustr_rep(s)->len;
    unsigned ret = -1;

    if (pos < size) {
        const uchar16 *data = s->p;
        unsigned n = size - pos;
        const uchar16 *p = tfind(data + pos, n, &c);

        if (p)
            ret = p - data;
    }
    return ret;
}

struct ustr *ustr_replace_safe(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2) __asm__("FUN_080baee0");
struct ustr *ustr_replace_safe(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2)
{
    unsigned dnew = k2 - k1;
    unsigned dold = i2 - i1;
    unsigned dmax = 0x1ffffffe;
    unsigned off;

    if (dmax <= dnew)
        throw_length_error(s_m_replace);
    off = i1 - s->p;
    ustr_mutate(s, off, dold, dnew);
    if (dnew)
        copy_chars(s->p + off, k1, k2);
    return s;
}

struct ustr *ustr_append_buf(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baf80");
struct ustr *ustr_append_buf(struct ustr *s, const uchar16 *p, unsigned n)
{
    unsigned len = n + ustr_rep(s)->len;

    if (len > ustr_rep(s)->cap)
        ustr_reserve(s, len);
    return ustr_replace_safe(s, s->p + ustr_rep(s)->len, s->p + ustr_rep(s)->len, p, p + n);
}

uchar16 *ustr_rep_clone(struct ustr_rep *r, const void *a, unsigned res) __asm__("FUN_080bb000");
uchar16 *ustr_rep_clone(struct ustr_rep *r, const void *a, unsigned res)
{
    unsigned req = r->len + res;
    struct ustr_rep *n;

    if (req > r->cap && req > 0x7f1)
        n = ustr_rep_create(req > 2 * r->cap ? req : 2 * r->cap, a);
    else
        n = ustr_rep_create(req, a);
    if (r->len)
        memcpy(rep_data(n), rep_data(r), r->len * sizeof(uchar16));
    n->len = r->len;
    rep_data(n)[r->len] = 0;
    return rep_data(n);
}

struct ustr *ustr_replace_buf(struct ustr *s, unsigned pos, unsigned n1, const uchar16 *p, unsigned n2) __asm__("FUN_080bb080");
struct ustr *ustr_replace_buf(struct ustr *s, unsigned pos, unsigned n1, const uchar16 *p, unsigned n2)
{
    const unsigned size = ustr_rep(s)->len;
    unsigned foldn1;

    if (pos > size)
        throw_out_of_range(s_replace);
    foldn1 = n1;
    if (size - pos <= n1)
        foldn1 = size - pos;
    if (size - foldn1 > 0x1ffffffe - n2)
        throw_length_error(s_replace);
    if (is_shared(ustr_rep(s)) || ptr_less(p, s->p) || ptr_less(s->p + size, p))
        return ustr_replace_safe(s, it_add(s->p, pos), it_add(it_add(s->p, pos), foldn1), p, p + n2);
    else {
        struct input_tag t = { 0 };

        return ustr_replace_input(s, it_add(s->p, pos), it_add(it_add(s->p, pos), foldn1), p, p + n2, t);
    }
}
