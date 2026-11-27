/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: sprintf=0x08045aec _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7reserveEj=0x0804551c _ZNSs7replaceEjjPKcj=0x080454ec _ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc=0x080451b0 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct sstr {
    char *p;
};
typedef int __attribute__((may_alias)) aint;
struct srep {
    unsigned size, cap;
    aint ref;
};
extern const char s_fmt_u[] __asm__("s_082a6d78");
extern const char s_fmt_d[] __asm__("s_082a6d7c");
int sprintf(char *buf, const char *fmt, ...);
void str_assign(struct ustr *s, const char *c) __asm__("FUN_080b72e0");
void str_assign_b(struct ustr *s, const char *c) __asm__("FUN_080b7360");
void sstr_leak_hard(struct sstr *s) __asm__("_ZNSs12_M_leak_hardEv");
void sstr_reserve(struct sstr *s, unsigned n) __asm__("_ZNSs7reserveEj");
void sstr_replace(struct sstr *s, unsigned pos, unsigned n1, const char *p, unsigned n2) __asm__("_ZNSs7replaceEjjPKcj");
void sstr_replace_aux(struct sstr *s, char *b, char *e, unsigned n, char c) __asm__("_ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc");

int ustr_to_utf8(const struct ustr *u, struct sstr *s) __asm__("FUN_080b8820");

static inline struct srep *srep(struct sstr *s)
{
    return (struct srep *)s->p - 1;
}

static inline int sstr_leaked(struct sstr *s)
{
    return srep(s)->ref < 0;
}

static inline char *sstr_begin(struct sstr *s)
{
    if (!sstr_leaked(s))
        sstr_leak_hard(s);
    return s->p;
}

static inline char *sstr_end(struct sstr *s)
{
    if (!sstr_leaked(s))
        sstr_leak_hard(s);
    return s->p + srep(s)->size;
}

static inline void sstr_erase(struct sstr *s, char *first, char *last)
{
    sstr_replace(s, first - s->p, last - first, s->p, 0);
    srep(s)->ref = -1;
}

static inline void sstr_push(struct sstr *s, char c)
{
    char *e = s->p + srep(s)->size;
    sstr_replace_aux(s, e, e, 1, c);
}

static inline int it_ne(const uchar16 *a, const uchar16 *b)
{
    return a != b;
}

static inline const uchar16 *ustr_end(const struct ustr *u)
{
    return u->p + ((const struct srep *)u->p - 1)->size;
}

int ustr_to_utf8(const struct ustr *u, struct sstr *s)
{
    const uchar16 *it;
    unsigned n;
    sstr_erase(s, sstr_begin(s), sstr_end(s));
    it = u->p;
    n = 0;
    for (;;) {
        if (!it_ne(it, ustr_end(u)))
            break;
        if (*it > 0x7ff)
            n += 3;
        else if (*it > 0x7f)
            n += 2;
        else
            n += 1;
        it++;
    }
    sstr_reserve(s, n);
    it = u->p;
    for (;;) {
        if (!it_ne(it, ustr_end(u)))
            break;
        if (*it > 0x7ff) {
            sstr_push(s, (char)(*it >> 12 | 0xe0));
            sstr_push(s, (char)((*it >> 6 & 0x3f) | 0x80));
            sstr_push(s, (char)((*it & 0x3f) | 0x80));
        } else if (*it > 0x7f) {
            sstr_push(s, (char)((*it >> 6 & 0x1f) | 0xc0));
            sstr_push(s, (char)((*it & 0x3f) | 0x80));
        } else
            sstr_push(s, (char)*it);
        it++;
    }
    return 0;
}
