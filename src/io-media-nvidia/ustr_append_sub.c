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
struct fwd_tag {
    char c;
};
void *memcpy(void *d, const void *s, unsigned n);
void throw_length_error(const char *s) __asm__("_ZSt20__throw_length_errorPKc");
void throw_out_of_range(const char *s) __asm__("_ZSt20__throw_out_of_rangePKc");
extern const char s_check[] __asm__("s_082a6dec");
extern const char s_m_replace[] __asm__("s_082a6dd0");
void ustr_mutate(struct ustr *s, unsigned pos, unsigned len1, unsigned len2) __asm__("FUN_080afe40");
void ustr_reserve(struct ustr *s, unsigned n) __asm__("FUN_080bab80");
uchar16 *ustr_construct(const uchar16 *b, const uchar16 *e, const void *a, struct fwd_tag t) __asm__("FUN_080bb980");

static inline struct ustr_rep *ustr_rep(const struct ustr *s)
{
    return (struct ustr_rep *)s->p - 1;
}

static inline const uchar16 *it_add(const uchar16 *p, unsigned n)
{
    return p + n;
}

static inline uchar16 *ustr_iend(const struct ustr *s)
{
    return s->p + ustr_rep(s)->len;
}

static inline const uchar16 *mk_cit(const uchar16 *p)
{
    const uchar16 *const *r = &p;

    return *r;
}

static inline uchar16 *mk_it(uchar16 *p)
{
    uchar16 *const *r = &p;

    return *r;
}

static inline unsigned ustr_size(const struct ustr *s)
{
    return ustr_rep(s)->len;
}

static inline const unsigned *umin(const unsigned *a, const unsigned *b)
{
    if (*b < *a)
        return b;
    return a;
}

static inline const uchar16 *ustr_check(const struct ustr *s, unsigned pos)
{
    if (pos > ustr_rep(s)->len)
        throw_out_of_range(s_check);
    return it_add(s->p, pos);
}

static inline const uchar16 *ustr_fold(const struct ustr *s, unsigned pos, unsigned off)
{
    const unsigned rest = ustr_rep(s)->len - pos;
    const _Bool testn = !(rest <= off);
    const unsigned newoff = testn ? off : rest;

    return it_add(it_add(s->p, pos), newoff);
}

struct ustr *ustr_replace_safe_c(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2) __asm__("FUN_080bb8a0");

static inline unsigned cit_diff(const uchar16 *const a, const uchar16 *const b)
{
    return a - b;
}

static inline void copy_chars(uchar16 *p, const uchar16 *k1, const uchar16 *k2)
{
    memcpy(p, k1, cit_diff(k2, k1) * sizeof(uchar16));
}

static inline const uchar16 *const *cbase(const uchar16 *const *p)
{
    return p;
}

static inline void copy_chars_r(uchar16 *p, const uchar16 *const *k1, const uchar16 *const *k2)
{
    copy_chars(p, *cbase(k1), *cbase(k2));
}

struct ustr *ustr_append_sub(struct ustr *s, const struct ustr *str, unsigned pos, unsigned n) __asm__("FUN_080bb7c0");
struct ustr *ustr_append_sub(struct ustr *s, const struct ustr *str, unsigned pos, unsigned n)
{
    unsigned t = ustr_rep(str)->len - pos;
    unsigned len = *umin(&t, &n) + ustr_size(s);

    if (len > ustr_rep(s)->cap)
        ustr_reserve(s, len);
    return ustr_replace_safe_c(s, mk_it(ustr_iend(s)), mk_it(ustr_iend(s)), mk_cit(ustr_check(str, pos)), mk_cit(ustr_fold(str, pos, n)));
}

struct ustr *ustr_replace_safe_c(struct ustr *s, uchar16 *i1, uchar16 *i2, const uchar16 *k1, const uchar16 *k2)
{
    unsigned dnew = cit_diff(k2, k1);
    unsigned dold = i2 - i1;
    unsigned dmax = 0x1ffffffe;
    unsigned off;

    if (dmax <= dnew)
        throw_length_error(s_m_replace);
    off = i1 - s->p;
    ustr_mutate(s, off, dold, dnew);
    if (dnew)
        copy_chars_r(s->p + off, &k1, &k2);
    return s;
}

void ustr_init_range(struct ustr *s, const uchar16 *b, const uchar16 *e, const void *a) __asm__("FUN_080bb940");
void ustr_init_range(struct ustr *s, const uchar16 *b, const uchar16 *e, const void *a)
{
    struct fwd_tag t = { 0 };

    s->p = ustr_construct(b, e, a, t);
}
